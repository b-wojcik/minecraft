#include "game_manager.h"

void GameManager::run() {
	float deltaTime;
	float lastTime = Window::get().time();
	float currentTime;

	Window::get().setClearColor(0.39f, 0.70f, 0.96f);

	while (!Window::get().shouldClose()) {
		currentTime = Window::get().time();
		deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		Window::get().beginFrame();

		update(deltaTime);
		draw();

		Window::get().endFrame();
	}
}

void GameManager::draw() {
	glBindFramebuffer(GL_FRAMEBUFFER, FBO);
	glViewport(0, 0, 2560, 1440);

	glEnable(GL_DEPTH_TEST);

	glPolygonMode(
		GL_FRONT_AND_BACK,
		showWireframe ? GL_LINE : GL_FILL
	);

	GLuint drawBuffers[] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 };
	glDrawBuffers(2, drawBuffers);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	cameraProjView = cameraProjection * camera.getView();

	// draw the world
	ShaderCache::get().use(voxelProgram);

	ShaderCache::get().setMat4(
		voxelProgram, 
		"uProjView", 
		cameraProjView
	);

	world.draw();

	// draw the block highlight
	if (drawHighlight) {
		ShaderCache::get().use(highlightProgram);

		ShaderCache::get().setMat4(
			highlightProgram,
			"uProjView",
			cameraProjView
		);

		ShaderCache::get().setVec3(
			highlightProgram,
			"uPosition",
			highlightPos
		);

		ShaderCache::get().setFloat(
			highlightProgram,
			"uTime",
			Window::get().time()
		);

		glDepthFunc(GL_GEQUAL);
		glDepthMask(GL_FALSE);

		highlightMesh.draw();

		glDepthFunc(GL_GREATER);
		glDepthMask(GL_TRUE);
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, Window::get().getState().width, Window::get().getState().height);

	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	ShaderCache::get().use(postprocProgram);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, albedoTexture);
	ShaderCache::get().setInt(postprocProgram, "uAlbedo", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, normalTexture);
	ShaderCache::get().setInt(postprocProgram, "uNormal", 1);

	screenMesh.draw();
}

void GameManager::update(float deltaTime) {
	camera.update(deltaTime);

	glm::vec3 normal;

	drawHighlight = world.raycastForBlock(
		camera.getPosition(),
		camera.getDirection(),
		4.5f,
		highlightPos,
		normal
	);

	if (drawHighlight) {
		highlightPos += glm::vec3(0.5f);

		if (Input::get().didKeyClick(KeyCode::Mouse1)) {
			world.replaceBlock(highlightPos, BLOCK_AIR);
		}
		if (Input::get().didKeyClick(KeyCode::Mouse2)) {
			world.replaceBlock(highlightPos + normal, BLOCK_PLANKS);
		}
	}

	if (Input::get().didKeyClick(KeyCode::Digit1)) {
		showWireframe = false;
	} else if (Input::get().didKeyClick(KeyCode::Digit2)) {
		showWireframe = true;
	}

	if (Input::get().didKeyClick(KeyCode::Escape)) {
		Window::get().close();
	}
	if (Input::get().didKeyClick(KeyCode::F11)) {
		Window::get().setFullscreen(
			!Window::get().isFullscreen()
		);
	}
}

void GameManager::initialize() {
	if (initialized) return;
	initialized = true;

	Window::get().create(1920, 1080, "Voxel");
	Window::get().setVsync(false);
	Window::get().setFullscreenMode(FullscreenMode::Native);

	camera.create(90.0f, 0.8f, 24.0f);
	cameraProjection = camera.getProjection();

	setDrawOptions();
	loadShaders();
	loadTextures();

	createFramebuffer();

	// create the world
	float t = Window::get().time();
	world.create(camera.getPosition());
	std::cout << "TOTAL TIME: " << Window::get().time() - t << '\n';

	highlightMesh.create();
	screenMesh.create(2.0f);
}

void GameManager::setDrawOptions() {
	// face culling
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	// enable depth test
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_GREATER);
	glClipControl(GL_LOWER_LEFT, GL_ZERO_TO_ONE);
	glClearDepth(0.0f);

	// enable blending
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void GameManager::loadShaders() {
	voxelProgram = ShaderCache::get().load(
		"assets/shaders/voxel.vert",
		"assets/shaders/voxel.frag"
	);

	highlightProgram = ShaderCache::get().load(
		"assets/shaders/highlight.vert",
		"assets/shaders/highlight.frag"
	);

	postprocProgram = ShaderCache::get().load(
		"assets/shaders/postproc.vert",
		"assets/shaders/postproc.frag"
	);

	ShaderCache::get().use(voxelProgram);
	ShaderCache::get().setInt(voxelProgram, "uTexture", 0);
}

void GameManager::loadTextures() {
	TextureArray::get().create();

	// grass
	TextureArray::get().loadTexture("assets/textures/grass_side.png", 3 * BLOCK_GRASS);
	TextureArray::get().loadTexture("assets/textures/dirt.png", 3 * BLOCK_GRASS + 1);
	TextureArray::get().loadTexture("assets/textures/grass_top.png", 3 * BLOCK_GRASS + 2);

	// dirt
	TextureArray::get().loadTexture("assets/textures/dirt.png", 3 * BLOCK_DIRT);
	TextureArray::get().loadTexture("assets/textures/dirt.png", 3 * BLOCK_DIRT + 1);
	TextureArray::get().loadTexture("assets/textures/dirt.png", 3 * BLOCK_DIRT + 2);

	// stone
	TextureArray::get().loadTexture("assets/textures/stone.png", 3 * BLOCK_STONE);
	TextureArray::get().loadTexture("assets/textures/stone.png", 3 * BLOCK_STONE + 1);
	TextureArray::get().loadTexture("assets/textures/stone.png", 3 * BLOCK_STONE + 2);

	// snow
	TextureArray::get().loadTexture("assets/textures/snow.png", 3 * BLOCK_SNOW);
	TextureArray::get().loadTexture("assets/textures/snow.png", 3 * BLOCK_SNOW + 1);
	TextureArray::get().loadTexture("assets/textures/snow.png", 3 * BLOCK_SNOW + 2);

	// planks
	TextureArray::get().loadTexture("assets/textures/planks.png", 3 * BLOCK_PLANKS);
	TextureArray::get().loadTexture("assets/textures/planks.png", 3 * BLOCK_PLANKS + 1);
	TextureArray::get().loadTexture("assets/textures/planks.png", 3 * BLOCK_PLANKS + 2);

	TextureArray::get().generateMipmaps();
}

void GameManager::createFramebuffer() {
	// FBO
	glGenFramebuffers(1, &FBO);
	glBindFramebuffer(GL_FRAMEBUFFER, FBO);

	// texture
	glGenTextures(1, &albedoTexture);
	glBindTexture(GL_TEXTURE_2D, albedoTexture);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2560, 1440, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, albedoTexture, 0);

	// texture1
	glGenTextures(1, &normalTexture);
	glBindTexture(GL_TEXTURE_2D, normalTexture);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, 2560, 1440, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, normalTexture, 0);

	// RBO
	glGenRenderbuffers(1, &RBO);
	glBindRenderbuffer(GL_RENDERBUFFER, RBO);

	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT32, 2560, 1440);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, RBO);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;

	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
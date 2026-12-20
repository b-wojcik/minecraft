#include "game_manager.h"

void GameManager::run() {
	float deltaTime;
	float lastTime = Window::get().time();
	float currentTime;

	glClearColor(0.39f, 0.70f, 0.96f, 1.0f);

	while (!Window::get().shouldClose()) {
		currentTime = Window::get().time();
		deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		Window::get().beginFrame();

		// update framebuffer size if needed
		if (
			Window::get().width() != framebufferWidth ||
			Window::get().height() != framebufferHeight
		) {
			resizeFramebuffer();
		}

		update(deltaTime);
		draw();

		Window::get().endFrame();
	}
}

void GameManager::update(float deltaTime) {
	player.update(deltaTime);

	const Camera& camera = player.getCamera();
	glm::vec3 normal;

	drawHighlight = world.raycastForBlock(
		camera.position,
		camera.direction,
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

void GameManager::draw() {
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferObject);

	static const GLuint drawBuffers[] = {
		GL_COLOR_ATTACHMENT0,
		GL_COLOR_ATTACHMENT1,
		GL_COLOR_ATTACHMENT2
	};
	glDrawBuffers(3, drawBuffers);

	glEnable(GL_DEPTH_TEST);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// make sure that normal values are 0 by default
	// to prevent directional light changing the background color
	static const float black[] = {
		0.0f, 0.0f, 0.0f
	};
	glClearTexImage(normalTexture, 0, GL_RGB, GL_FLOAT, black);
	glClearTexImage(positionTexture, 0, GL_RGB, GL_FLOAT, black);

	glPolygonMode(
		GL_FRONT_AND_BACK,
		showWireframe ? GL_LINE : GL_FILL
	);

	// draw the world
	ShaderCache::get().use(voxelProgram);

	ShaderCache::get().setMat4(
		voxelProgram,
		"uProjView",
		cameraProjection * player.getCamera().view
	);

	world.draw();

	// draw the block highlight
	if (drawHighlight) {
		ShaderCache::get().use(highlightProgram);

		ShaderCache::get().setMat4(
			highlightProgram,
			"uProjView",
			cameraProjection * player.getCamera().view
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

	// draw onto the screen
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	ShaderCache::get().use(postprocProgram);
	screenMesh.draw();
}

void GameManager::initialize() {
	if (initialized) return;
	initialized = true;

	Window::get().create(1920, 1080, "Voxel", true);
	Window::get().setVsync(false);
	Window::get().setFullscreenMode(FullscreenMode::Native);

	setDrawOptions();
	loadShaders();
	loadTextures();

	createFramebuffer();

	// initialize the player
	player.initialize();
	cameraProjection = player.getCamera().projection;

	// create the world
	float t = Window::get().time();
	world.create(player.position);
	std::cout << "TOTAL TIME: " << Window::get().time() - t << '\n';

	highlightMesh.create();
	screenMesh.create();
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
	framebufferWidth = Window::get().width();
	framebufferHeight = Window::get().height();

	// frame buffer object
	glGenFramebuffers(1, &frameBufferObject);
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferObject);

	// albedo texture
	glGenTextures(1, &albedoTexture);
	glBindTexture(GL_TEXTURE_2D, albedoTexture);

	glTexImage2D(
		GL_TEXTURE_2D, 
		0, 
		GL_RGB, 
		framebufferWidth, 
		framebufferHeight, 
		0, 
		GL_RGB, 
		GL_UNSIGNED_BYTE, 
		NULL
	);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, albedoTexture, 0);

	// normal texture
	glGenTextures(1, &normalTexture);
	glBindTexture(GL_TEXTURE_2D, normalTexture);

	glTexImage2D(
		GL_TEXTURE_2D, 
		0, 
		GL_RGB16F, 
		framebufferWidth, 
		framebufferHeight, 
		0, 
		GL_RGB, 
		GL_UNSIGNED_BYTE, 
		NULL
	);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, normalTexture, 0);

	// position texture
	glGenTextures(1, &positionTexture);
	glBindTexture(GL_TEXTURE_2D, positionTexture);

	glTexImage2D(
		GL_TEXTURE_2D, 
		0, 
		GL_RGB32F, 
		framebufferWidth, 
		framebufferHeight, 
		0, 
		GL_RGB, 
		GL_UNSIGNED_BYTE, 
		NULL
	);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, positionTexture, 0);

	// depth buffer
	glGenRenderbuffers(1, &depthBuffer);
	glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);

	glRenderbufferStorage(
		GL_RENDERBUFFER, 
		GL_DEPTH_COMPONENT32, 
		framebufferWidth, 
		framebufferHeight
	);

	// attach depth buffer to the framebuffer
	glFramebufferRenderbuffer(
		GL_FRAMEBUFFER, 
		GL_DEPTH_ATTACHMENT, 
		GL_RENDERBUFFER, 
		depthBuffer
	);

	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
		PROGRAM_ERROR(
			"GameManager::createFramebuffer(): failed to complete the framebuffer"
		);
	}

	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	ShaderCache::get().use(postprocProgram);

	// bind the textures
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, albedoTexture);
	ShaderCache::get().setInt(postprocProgram, "uAlbedo", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, normalTexture);
	ShaderCache::get().setInt(postprocProgram, "uNormal", 1);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, positionTexture);
	ShaderCache::get().setInt(postprocProgram, "uPosition", 2);
}

void GameManager::resizeFramebuffer() {
	glDeleteFramebuffers(1, &frameBufferObject);

	glDeleteTextures(1, &albedoTexture);
	glDeleteTextures(1, &normalTexture);
	glDeleteTextures(1, &positionTexture);

	glDeleteRenderbuffers(1, &depthBuffer);

	createFramebuffer();
}
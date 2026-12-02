#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION

#include "Application.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <stdio.h>


#include <memory>

#include "Callbacks.h"

#include "Scenes/SolarSystemScene.hpp"
#include "Scenes/TriangleTranslateRotateScene.hpp"
#include "Scenes/TriangleRotateTranslateScene.hpp"
#include "Scenes/ColorInterpolationScene.hpp"
#include "Scenes/ForestScene.hpp"
#include "Scenes/LightingScene.hpp"
#include "Scenes/PhongAmbientScene.hpp"
#include "Scenes/PhongDiffuseScene.hpp"
#include "Scenes/PhongSpecularScene.hpp"
#include "Scenes/AmbientLightScene.hpp"
#include "Scenes/PointLightScene.hpp"
#include "Scenes/DirectionalLightScene.hpp"
#include "Scenes/SpotLightScene.hpp"
#include "Scenes/CV11Scene.hpp"
#include "Scenes/CV8Scene.hpp"
#include "Scenes/CV8SkydomeScene.hpp"
#include "Scenes/FionaScene.hpp"
#include "Scenes/CV8ModelTestScene.hpp"
#include "Scenes/CV9Scene.hpp"


#include "camera.h"

Application::Application() : window(nullptr)
{
}

Application::~Application()
{
	if (window != nullptr)
	{
		glUseProgram(0);
	}

	sceneManager.clear();

	if (window != nullptr)
	{
		glfwDestroyWindow(window);
		window = nullptr;
		glfwTerminate();
	}
}

bool Application::initialization()
{

	glfwSetErrorCallback(error_callback);

	// Initialize GLFW
	if (!glfwInit()) {
		//exit(EXIT_FAILURE);
		return false;
	}
	
	//Initialization of a specific version

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
#ifdef __APPLE__
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
#else
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
#endif
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	window = glfwCreateWindow(800, 600, "ZPG", NULL, NULL);
	if (!window)
	{
		glfwTerminate();

		return false;
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		glfwDestroyWindow(window);
		window = nullptr;
		glfwTerminate();
		return false;
	}



	registerCallbacks(window, this);

	return true;
}

void Application::run()
{
	sceneManager.addScene(std::make_unique<SolarSystemScene>());
	sceneManager.addScene(std::make_unique<ForestScene>());
	// sceneManager.addScene(std::make_unique<LightingScene>());
	// sceneManager.addScene(std::make_unique<CV8Scene>());
	// sceneManager.addScene(std::make_unique<CV8SkydomeScene>());
	// sceneManager.addScene(std::make_unique<FionaScene>());
	// sceneManager.addScene(std::make_unique<CV8ModelTestScene>());
	// sceneManager.addScene(std::make_unique<CV9Scene>());
	sceneManager.addScene(std::make_unique<AmbientLightScene>());
	sceneManager.addScene(std::make_unique<PointLightScene>());
	sceneManager.addScene(std::make_unique<DirectionalLightScene>());
	sceneManager.addScene(std::make_unique<SpotLightScene>());
	sceneManager.addScene(std::make_unique<CV11Scene>());
	sceneManager.addScene(std::make_unique<PhongAmbientScene>());
	sceneManager.addScene(std::make_unique<PhongDiffuseScene>());
	sceneManager.addScene(std::make_unique<PhongSpecularScene>());
	sceneManager.addScene(std::make_unique<ColorInterpolationScene>());
	sceneManager.addScene(std::make_unique<TriangleTranslateRotateScene>());
	sceneManager.addScene(std::make_unique<TriangleRotateTranslateScene>());
	sceneManager.switchScene(1);

	glfwSetWindowTitle(window, sceneManager.getActiveScene().getName().c_str());

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);

	inputManager.handleResize(width, height);


	glEnable(GL_DEPTH_TEST);

	double previousTime = glfwGetTime();
	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();
		if (glfwWindowShouldClose(window))
		{
			break;
		}

		double currentTime = glfwGetTime();
		double deltaTime = currentTime - previousTime;
		previousTime = currentTime;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		Scene& scene = sceneManager.getActiveScene();

		inputManager.updateMovement(scene, deltaTime);

		scene.update(deltaTime, static_cast<float>(currentTime));
		scene.Draw();

		inputManager.processClick(scene);

		glfwSwapBuffers(window);


	}

}

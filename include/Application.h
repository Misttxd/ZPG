#pragma once


#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <memory>

#include "SceneManager.hpp"
#include "InputManager.h"

class Application
{
public:
	Application();
	~Application();

	bool initialization();

	void run();
	InputManager& getInputManager() { return inputManager; }

private:
	GLFWwindow* window;
	SceneManager sceneManager;
	InputManager inputManager{window, sceneManager};

};

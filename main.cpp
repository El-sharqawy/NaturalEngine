#include <iostream>

#include "src/BackEnd/GLFW.h"
#include <GLFW/glfw3.h>

#include "src/BackEnd/BackEnd.h"

// This is a simple C++ program that initializes GLFW and creates a window.
int main()
{
	std::cout << "We are all alone on life's journey, held captive by the limitations of human consciousness.\n";

	CGLFW* pGLFW;

	pGLFW = new CGLFW;
	if (!pGLFW->InitializeGLFW(ERenderingAPI::API_OPENGL, EWindowMode::WINDOWED))
	{
		sys_err("Failed to Initialize GLFW");
		return (EXIT_FAILURE);
	}

	glfwMakeContextCurrent(pGLFW->GetWindow());

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD\n";
		glfwDestroyWindow(pGLFW->GetWindow());
		glfwTerminate();
		return (EXIT_FAILURE);
	}

	glfwShowWindow(pGLFW->GetWindow());

	while (!glfwWindowShouldClose(pGLFW->GetWindow()))
	{
		glfwPollEvents();
		glfwSwapBuffers(pGLFW->GetWindow());
	}

	delete pGLFW;

	std::cout << "Hello, World!";
	return (EXIT_SUCCESS);
}
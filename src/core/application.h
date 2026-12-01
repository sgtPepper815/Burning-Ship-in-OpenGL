#pragma once
#include <shared.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Application
{
public:

	Application() = default;
	Application(Application&) = delete;
	Application& operator=(Application&) = delete;

	~Application();

	void init(const char* title, unsigned int width, unsigned int height);
	void run();

	void process_input();

private:
	GLFWwindow* m_window = nullptr;


};
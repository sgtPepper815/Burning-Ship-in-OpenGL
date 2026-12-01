#include "application.h"
#include "shader.h"
#include <iostream>
#include <cmath>

float zoom = 1.0f;
float centerX = -0.75f;
float centerY = 0.0f;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

void framebuffer_callback(GLFWwindow* window, int width, int height);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

Application::~Application()
{
	glfwDestroyWindow(m_window);
	glfwTerminate();
}

void Application::init(const char* title, unsigned int width, unsigned int height)
{
	if (!glfwInit())
	{
		std::cout << "Failed to init GLFW!" << std::endl;
		return;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	m_window = glfwCreateWindow(width, height, title, NULL, NULL);

	if (!m_window)
	{
		std::cout << "Failed to create GLFW window!" << std::endl;
		glfwTerminate();
		return;
	}

	glfwMakeContextCurrent(m_window);
	glfwSetFramebufferSizeCallback(m_window, framebuffer_callback);
	glfwSetScrollCallback(m_window, scroll_callback);


	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to init glad!" << std::endl;
		return;
	}
}

void Application::run()
{
	Shader shader("shader/shader.vert", "shader/shader.frag");

	float vertices[] = {
		// positions       
		 1.0f, -1.0f, 0.0f,  // bottom right
		-1.0f, -1.0f, 0.0f,  // bottom left
		 1.0f,  1.0f, 0.0f,  // top right

		 1.0f,  1.0f, 0.0f,  // top right
		-1.0f,  1.0f, 0.0f,  // top left
		-1.0f, -1.0f, 0.0f,  // bottom left 
	};

	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	
	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	while (!glfwWindowShouldClose(m_window))
	{
		float currentFrame = static_cast<float>(glfwGetTime());

		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		process_input();

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		int width, height;
		glfwGetFramebufferSize(m_window, &width, &height);

		shader.use();

		shader.setFloat("width", (float)width);
		shader.setFloat("height", (float)height);
		shader.setFloat("zoom", zoom);
		shader.setFloat("centerX", centerX);
		shader.setFloat("centerY", centerY);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 6);

		glfwSwapBuffers(m_window);
		glfwPollEvents();
	}
}

void Application::process_input()
{
	if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(m_window, true);
	}

	float speed = 0.5f / zoom * deltaTime;

	if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
		centerY -= speed;

	if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
		centerY += speed;

	if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
		centerX -= speed;

	if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
		centerX += speed;
}

void framebuffer_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);	
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	zoom *= std::pow(1.1f, static_cast<float>(yoffset));
}

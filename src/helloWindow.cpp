// first opengl file. trying to generate a window
#include <glad/glad.h>  // Important: GLAD first!
#include <GLFW/glfw3.h>
#include <iostream>
using namespace std;
void framebuffer_size_callback(GLFWwindow* window, int height, int width)
    {
        glViewport(0,0,width,height);
    }

// input control function for glfw window
void processInput(GLFWwindow* window)
{
    if(glfwGetKey(window,GLFW_KEY_ESCAPE) == GLFW_PRESS) // if escape button is pressed, close the window. if not pressed, getKey returns GLFW_RELEASE
    {
        glfwSetWindowShouldClose(window,true);
    }
}
int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE)

    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);

    if (window == NULL)
    {
        cout << "Failed to create Window";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }  

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    while(!glfwWindowShouldClose(window)) // render loop. an iteration of the render loop is called a **frame**
    {
        // input handling
        processInput(window);

        // render stuff
        glClearColor(0.1f, 0.3f, 0.3f, 1.0f); // last param (alpha) is for opacity. 1.0 is fully opaque, 0.0 fully transparent.
        glClear(GL_COLOR_BUFFER_BIT);

        // check call events
        glfwSwapBuffers(window); // swap the 2d buffer of color values with each pixed in glfw window
        glfwPollEvents();  // checks if any events are triggered (keyboard input/ mouse movement)
    }

    glfwTerminate();

}   

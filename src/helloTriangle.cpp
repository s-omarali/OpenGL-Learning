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

        // shader glsl 
    const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

    float vertices[] = {
    -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
     0.0f,  0.5f, 0.0f
    }; // even though this is a 1d array, opengl is reading it as 3d data, so three vertices

    // need to malloc the gpu with vertex buffer objects
    unsigned int VBO;
    glGenBuffers(1,&VBO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO); // specify that it is a vertex buffer object

    // copy vertex data to buffer
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),&vertices[0],GL_STATIC_DRAW);

    // need to create vertex shader object : processes individidual vertex positions and maps 3d coords to 2d screen space
    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader,1,&vertexShaderSource,NULL);
    glCompileShader(vertexShader);

    // shader compilation verification
    int  success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if(!success)
    {
    glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
    cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << endl;
    }

    // fragment shader to determine color of each pixel on screen
    const char* fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "};\0"; 

    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // link the shaders in a shader program
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram(); // retruns the id reference the the program object

    // attach to prgram and link
    glAttachShader(shaderProgram,vertexShader);
    glAttachShader(shaderProgram,fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    // dont need these anymore
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // now need to tell opengl how to connect vertex data to vertex shaders since we use a 1d array
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float), (void*)0); // the stride is num bytes between vertex attributes
    glEnableVertexAttribArray(0);
    glUseProgram(shaderProgram);

    // need a vertex array object (VAO) to store vertex attribute calls
    unsigned int VAO;
    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // 3. then set our vertex attributes pointers
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // ..:: Drawing code (in render loop) :: ..
    

    while(!glfwWindowShouldClose(window)) // render loop. an iteration of the render loop is called a **frame**
    {
        // input handling
        processInput(window);

        // render stuff
        glClearColor(0.1f, 0.3f, 0.3f, 1.0f); // last param (alpha) is for opacity. 1.0 is fully opaque, 0.0 fully transparent.
        glClear(GL_COLOR_BUFFER_BIT);

        // 4. draw the object
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);  
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // check call events
        glfwSwapBuffers(window); // swap the 2d buffer of color values with each pixed in glfw window
        glfwPollEvents();  // checks if any events are triggered (keyboard input/ mouse movement)
    }

    glfwTerminate();

}   

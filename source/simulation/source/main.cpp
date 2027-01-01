#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
/*
    gl is voor het tekenen
    glfw is voor window/input
*/
int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        GLFWwindow *window = glfwCreateWindow(800, 800, "3d-environement", NULL, NULL);
        if (!window)  {

         std::cout << "window failes " << std::endl;
         glfwTerminate();
         return -1;
        }

    glfwMakeContextCurrent(window); //wanna use the window, part of context

    gladLoadGL();
    glViewport(0, 0, 800, 800);

        while (!glfwWindowShouldClose(window) ) {
            glfwPollEvents(); //all queered events will happen

            glClearColor(0.06f, 0.13f, 0.17f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT); //dit is dus zet de kleur in backbuffer
            glfwSwapBuffers(window); //pak die backbuffer en zet het fronr
        }



    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
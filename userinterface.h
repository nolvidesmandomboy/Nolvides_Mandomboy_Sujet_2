#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include "pointlight.h"
#include "object.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"

#include <string>

class UserInterface
{
public:
    UserInterface(PointLight *pl, Object *o, GLFWwindow* window);
    ~UserInterface();

    void Bind(Shader *shader);
    void Draw();

private:
    PointLight *m_pl;
    Object *m_o;
    glm::vec3 m_ambiantLightColor;



};

#endif // USERINTERFACE_H

#include "userinterface.h"


UserInterface::UserInterface(PointLight *pl, Object *o, GLFWwindow* window):m_pl(pl), m_o(o),m_ambiantLightColor(0.2,0.2,0.2)
{
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
    ImGui::StyleColorsDark();
}

UserInterface::~UserInterface()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UserInterface::Bind(Shader *shader)
{
    shader->setUniform3fv("ambiantLight", m_ambiantLightColor);
    m_pl->Bind(shader);
}

void UserInterface::Draw()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::ColorEdit3("ambiant light color",&m_ambiantLightColor.x);
    ImGui::SliderFloat3("Point light position",&m_pl->position.x,-50,50);
    ImGui::ColorEdit3("Point light color",&m_pl->color.x);
    ImGui::SliderFloat3("Object position", &m_o->position.x,-5,5);
    ImGui::SliderFloat3("Object rotation", &m_o->rotationAngles.x,-3.14,3.14);
    ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

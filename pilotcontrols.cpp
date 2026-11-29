#include "pilotcontrols.h"
#include <cmath>
#include <iostream>

PilotControls::PilotControls(GLFWwindow* window, Camera *camera, Object *avion):
    Controls(window, camera), m_Avion(avion),
    m_Vitesse(8.0f), m_Cap(0.0f), m_Tangage(0.0f),
    m_VitesseMin(3.0f), m_VitesseMax(30.0f), m_Acceleration(8.0f),
    m_TangageMax(0.6f), m_VitesseRotation(1.0f), m_AltitudeMin(0.5f),
    m_DistanceCamera(10.0f), m_HauteurCamera(3.0f),
    m_OrbiteH(0.0f), m_OrbiteV(0.0f), m_SensibiliteOrbite(0.005f), m_DernierCurseur(-1.0f, -1.0f)

{
}

void PilotControls::update(float deltaTime, Shader *shader)
{

    auto enfoncee = [this](int touche) { return glfwGetKey(m_Window, touche) == GLFW_PRESS; };

    // Configuration touches du clavier AZERTY
    // GLFW nomme les touches selon leur position QWERTY : le « Z » d'un AZERTY est GLFW_KEY_W, le « Q » est GLFW_KEY_A.
    bool accelerer = enfoncee(GLFW_KEY_W)     || enfoncee(GLFW_KEY_UP);      // z ou flèche haut
    bool ralentir  = enfoncee(GLFW_KEY_S)     || enfoncee(GLFW_KEY_DOWN);    // s ou flèche bas
    bool gauche    = enfoncee(GLFW_KEY_A)     || enfoncee(GLFW_KEY_LEFT);    // q ou flèche gauche
    bool droite    = enfoncee(GLFW_KEY_D)     || enfoncee(GLFW_KEY_RIGHT);   // d ou flèche droite
    bool monter    = enfoncee(GLFW_KEY_SPACE);                               // espace : nez vers le haut
    bool descendre = enfoncee(GLFW_KEY_LEFT_SHIFT) || enfoncee(GLFW_KEY_RIGHT_SHIFT);   // shift : nez vers le bas

    // Vitesse avec vitesse minimale  et maximale
    if (accelerer) m_Vitesse += m_Acceleration * deltaTime;
    if (ralentir)  m_Vitesse -= m_Acceleration * deltaTime;
    m_Vitesse = glm::clamp(m_Vitesse, m_VitesseMin, m_VitesseMax);

    // Orientation horizontale (cap)
    if (gauche) m_Cap += m_VitesseRotation * deltaTime;
    if (droite) m_Cap -= m_VitesseRotation * deltaTime;

    // Orientation verticale (tangage)
    if (monter)    m_Tangage += m_VitesseRotation * deltaTime;
    if (descendre) m_Tangage -= m_VitesseRotation * deltaTime;
    m_Tangage = glm::clamp(m_Tangage, -m_TangageMax, m_TangageMax);

    // Diagnostic : à décommenter  si l'avion tourne tout seul
    // std::cout << "cap=" << m_Cap << " tangage=" << m_Tangage << " vitesse=" << m_Vitesse << std::endl;

    // Direction de l'avion (le nez pointe vers +Z quand cap = 0 et tangage = 0)
    glm::vec3 direction(
        std::cos(m_Tangage) * std::sin(m_Cap),
        std::sin(m_Tangage),
        std::cos(m_Tangage) * std::cos(m_Cap)
        );

    // Déplacement : distance = vitesse x temps écoulé
    m_Avion->position += direction * m_Vitesse * deltaTime;
    if (m_Avion->position.y < m_AltitudeMin)
        m_Avion->position.y = m_AltitudeMin;   // pour ne pas traverser le sol

    // Orientation visuelle de l'avion
    m_Avion->rotationAngles.y = m_Cap;
    m_Avion->rotationAngles.x = -m_Tangage;    // signe moins : une rotation positive autour de X baisse le nez (qui est en +Z)
    m_Avion->rotationAngles.z = 0.0f;

    // Orbite : clic gauche (ou molette) maintenu + déplacement de la souris
    bool orbite = glfwGetMouseButton(m_Window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS
                  || glfwGetMouseButton(m_Window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS;
    if (orbite)
    {
        double xpos, ypos;
        glfwGetCursorPos(m_Window, &xpos, &ypos);
        if (m_DernierCurseur.x != -1.0f)
        {
            m_OrbiteH -= m_SensibiliteOrbite * float(xpos - m_DernierCurseur.x);
            m_OrbiteV += m_SensibiliteOrbite * float(ypos - m_DernierCurseur.y);
        }
        m_DernierCurseur = glm::vec2(float(xpos), float(ypos));
    }
    else
    {
        // Bouton relâché : la caméra revient derrière l'avion
        //m_DernierCurseur = glm::vec2(-1.0f, -1.0f);
        //m_OrbiteH = 0.0f;
        //m_OrbiteV = 0.0f;
    }
    m_OrbiteV = glm::clamp(m_OrbiteV, -0.7f, 0.7f);

    // Caméra : derrière et au-dessus de l'avion, puis décalée par l'orbite
    glm::vec3 positionCamera = m_Avion->position - direction * m_DistanceCamera + glm::vec3(0.0f, m_HauteurCamera, 0.0f);
    glm::vec3 decalage = positionCamera - m_Avion->position;     // vecteur de l'avion vers la caméra

    // 1) rotation autour de la verticale (Y) : tourne autour de l'avion
    glm::mat4 rotationH = glm::rotate(glm::mat4(1.0f), m_OrbiteH, glm::vec3(0.0f, 1.0f, 0.0f));
    decalage = glm::vec3(rotationH * glm::vec4(decalage, 0.0f));

    // 2) rotation autour de l'axe horizontal perpendiculaire au décalage : monte ou descend la caméra
    glm::vec3 axe = glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), decalage);
    if (glm::length(axe) > 0.001f)
    {
        glm::mat4 rotationV = glm::rotate(glm::mat4(1.0f), -m_OrbiteV, glm::normalize(axe));
        decalage = glm::vec3(rotationV * glm::vec4(decalage, 0.0f));
    }

    positionCamera = m_Avion->position + decalage;
    glm::vec3 versAvion = glm::normalize(m_Avion->position - positionCamera);

    m_Camera->position = positionCamera;
    m_Camera->horizontalAngle = std::atan2(versAvion.x, versAvion.z);
    m_Camera->verticalAngle = std::asin(versAvion.y);

    m_Camera->Bind(shader);   // envoie la position de la caméra au shader (utile pour le spéculaire)
}
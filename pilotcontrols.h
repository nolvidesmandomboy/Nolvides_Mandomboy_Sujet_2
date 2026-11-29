#ifndef PILOTCONTROLS_H
#define PILOTCONTROLS_H

#include "controls.h"
#include "object.h"


class PilotControls : public Controls
{
public:
    PilotControls(GLFWwindow* window, Camera *camera, Object *avion);
    void update(float deltaTime, Shader *shader);

private:
    Object *m_Avion;

    float m_Vitesse;
    float m_Cap;
    float m_Tangage;

    float m_VitesseMin;
    float m_VitesseMax;
    float m_Acceleration;
    float m_TangageMax;
    float m_VitesseRotation;
    float m_AltitudeMin;

    float m_DistanceCamera;
    float m_HauteurCamera;
};


#endif // PILOTCONTROLS_H

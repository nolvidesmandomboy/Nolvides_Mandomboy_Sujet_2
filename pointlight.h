#ifndef POINTLIGHT_H
#define POINTLIGHT_H

#include "glm/glm.hpp"
#include "shader.h"

class PointLight
{
public:
    PointLight(glm::vec3 position, glm::vec3 color, float power);
    glm::vec3 position;
    glm::vec3 color;
    float power;
    void Bind(Shader *shader);
    void Unbind();
private:

};


#endif // POINTLIGHT_H

#include "pointlight.h"

PointLight::PointLight(glm::vec3 position, glm::vec3 color, float power):position(position), color(color),power(power)
{

}

void PointLight::Bind(Shader *shader)
{

    shader->setUniform3fv("lPosition",position);
    shader->setUniform3fv("lightColor",color);
    shader->setUniform1f("lightPower",power);

}

void PointLight::Unbind()
{

}

#ifndef OBJECT_H
#define OBJECT_H

#include <string>

#include <glm/glm.hpp>

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "indexbuffer.h"
#include "texture.h"
#include "uvbuffer.h"

class Object
{
public:
    Object(std::vector< glm::vec3 > vertices, std::vector< glm::vec2 > uvs, std::vector< glm::vec3 > normals, std::string texturePath);
    Object(const std::string  objPath, std::string texturePath);
    ~Object();
    void Bind() const;
    void Unbind() const;
    void Draw() const;
    glm::vec3 position;
    glm::vec3 rotationAngles;
    float scale = 1.0f;
    glm::mat4 getModelMatrix();

private:
    VertexBuffer *m_vb;
    IndexBuffer *m_ib;
    Texture *m_texture;
    UVBuffer *m_uvsb;
    VertexBuffer *m_normalsb;

    static bool loadOBJ(const char *path, std::vector<glm::vec3> &out_vertices, std::vector<glm::vec2> &out_uvs, std::vector<glm::vec3> &out_normals);


};

#endif // OBJECT_H

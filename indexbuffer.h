#ifndef INDEXBUFFER_H
#define INDEXBUFFER_H

#include <vector>
#include <map>

#include <glm/glm.hpp>

#include <string.h> // for memcmp


class IndexBuffer
{
private:
    unsigned int m_rendererID;
    unsigned int m_Count;
public:
    IndexBuffer(const unsigned int* data, unsigned int count);
    virtual ~IndexBuffer();

    void Bind() const;
    void Unbind() const;

    inline unsigned int GetCount() const {return m_Count;}
};

#endif // INDEXBUFFER_H

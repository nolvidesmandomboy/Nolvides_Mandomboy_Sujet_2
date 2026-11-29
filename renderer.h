#ifndef RENDERER_H
#define RENDERER_H

#include <GL/glew.h>
#include <iostream>
#include <signal.h>

#include "vertexarray.h"
#include "shader.h"
#include "object.h"

#ifdef _MSC_VER
#define ASSERT(x) if (!(x)) __debugbreak();
#elif defined(_WIN32)
#include <cstdlib>
#define ASSERT(x) if (!(x)) std::abort();
#else
#include <csignal>
#define ASSERT(x) if (!(x)) raise(SIGTRAP);
#endif
#define GLCall(x) GLClearError();\
    x;\
    ASSERT(GLLogCall(#x, __FILE__, __LINE__));

void GLClearError();

bool GLLogCall(const char* function, const char* file, int line);


class Renderer
{
public:
    Renderer();
    void Draw(const VertexArray& va, const Object& o, const Shader& shader) const;
    void Clear() const;
};

#endif // RENDERER_H

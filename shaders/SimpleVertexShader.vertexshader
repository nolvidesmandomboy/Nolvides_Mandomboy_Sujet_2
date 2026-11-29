#version 330 core
layout(location = 0) in vec3 vertexPosition_modelspace;
//layout(location = 1) in vec3 vertexColor;
layout(location = 1) in vec2 vertexUV;
layout(location = 2) in vec3 vertexNormal;


uniform mat4 MVP;
uniform mat4 M;

uniform vec3 lPosition;
uniform vec3 camPosition;


//out vec3 fragmentColor;
out vec2 UV;
out vec3 normal;
out vec3 lightDirection;
out vec3 camDirection;

void main(){
    gl_Position = MVP*vec4(vertexPosition_modelspace,1);
    //fragmentColor = vertexColor;
    UV = vertexUV;
    normal = (M*vec4(vertexNormal,0)).xyz;
    lightDirection = lPosition - (M*vec4(vertexPosition_modelspace,1)).xyz;
    camDirection = camPosition - (M*vec4(vertexPosition_modelspace,1)).xyz;
}

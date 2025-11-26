#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aUV;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 proj;
uniform vec3 locationShader; 

void main() {

    vec4 worldPos = vec4(aPos + locationShader, 1.0);

    gl_Position =  worldPos;

    TexCoord = aUV;
}

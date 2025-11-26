
#version 330 core
out vec4 FragColor;

in vec2 TexCoord;   // si defines coordenadas en el vertex shader
uniform sampler2D ourTexture;

void main()
{
    FragColor = texture(ourTexture, TexCoord);
}
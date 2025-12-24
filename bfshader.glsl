#version 330 core

in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D backgroundTex;

void main()
{
    FragColor = texture(backgroundTex, TexCoord);
}

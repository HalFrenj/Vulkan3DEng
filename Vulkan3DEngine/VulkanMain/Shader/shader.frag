#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragUV;

// 지금은 단색 출력 (텍스처 없어도 OK)
layout(location = 0) out vec4 outColor;

void main()
{
    outColor = vec4(fragColor, 1.0);
}
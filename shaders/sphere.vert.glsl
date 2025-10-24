#version 330 core

layout(location = 0) in vec3 aPos;       // Position du sommet dans le maillage
layout(location = 1) in vec3 aNormal;    // Normale du sommet

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;

out vec3 vNormal;
out vec3 vPosWorld;

void main()
{
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vPosWorld = worldPos.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    gl_Position = uProj * uView * worldPos;
}

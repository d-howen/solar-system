#version 330 core

in vec3 vNormal;
in vec3 vPosWorld;

out vec4 FragColor;

uniform vec3 uColor;
uniform vec3 uLightPos;

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vPosWorld);
    float diff = max(dot(N, L), 0.1); // lumière diffuse minimale
    vec3 color = uColor * diff;
    FragColor = vec4(color, 1.0);
}

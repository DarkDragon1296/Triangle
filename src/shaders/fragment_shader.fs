#version 330 core

in vec3 vWorldPos;
in vec3 vNormal;

out vec4 FragColor;

uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;

uniform bool isIntersection;
uniform bool isTriangle;

void main()
{
    vec3 result;
    vec3 N = normalize(vNormal);
    vec3 L = normalize(lightPos - vWorldPos);
    vec3 V = normalize(viewPos - vWorldPos);
    vec3 H = normalize(L + V);

    vec3 ambient = 0.25f * lightColor;

    float diff_strength = min(10.0f / length(lightPos - vWorldPos), 1.0f);
    float diff = abs(dot(N, L)) * diff_strength;
    vec3 diffuse = diff * lightColor;

    float spec_strength = 0.8f;
    float spec = pow(abs(dot(N, V)), 256) * spec_strength;
    vec3 specular = 1.0f * spec * lightColor;

    if (isIntersection) {
        result = (diffuse + ambient + specular) * vec3(1.0f, 0.0f, 0.0f);
    } else {
        result = (diffuse + ambient + specular) * vec3(1.0f, 1.0f, 0.0f);
    }

    FragColor = vec4(result, 1.0f);
}
#version 330 core

struct Material {
    vec3 diffuse_color;
    vec3 specular_color;
    vec3 ambient_color;
    float shininess;
    bool has_texture;
    sampler2D diffuse_texture;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

out vec4 FragColor;

uniform Material material;
uniform PointLight light;
uniform vec3 viewPos;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 base_color;

    if (material.has_texture) {
        base_color = texture(material.diffuse_texture, TexCoords).rgb; //color from picture in TexCoords place
    }
    else {
        base_color = material.diffuse_color;
    }

    vec3 lightDir = normalize(light.position - FragPos); //vector to light
    vec3 viewDir = normalize(viewPos - FragPos); //vector to camera
    vec3 halfwayDir = normalize(lightDir + viewDir);

    float distance = length(light.position - FragPos); //for light fading
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * distance * distance); //light fading

    vec3 ambient = light.ambient * material.ambient_color * base_color; //background

    float diff = max(dot(norm, lightDir), 0.0); // how much it is turned towards the light
    vec3 diffuse = light.diffuse * diff * base_color;

    float spec = pow(max(dot(norm, halfwayDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * material.specular_color;

    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;

    vec3 result = ambient + diffuse + specular;

    FragColor = vec4(result, 1.0); //1.0 - absolutely opaque
}
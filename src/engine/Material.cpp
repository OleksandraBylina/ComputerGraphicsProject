//
// Created by Олександра Биліна on 26.05.2026.
//

#include "Material.h"

Material::Material() {
    diffuse_color = glm::vec3(1.0f);
    specular_color = glm::vec3(1.0f);
    ambient_color = glm::vec3(1.0f);
    shininess = 1.0f;
}

Material::Material(glm::vec3 diffuse_color, glm::vec3 specular_color, glm::vec3 ambient_color, float shininess) {
    this->diffuse_color = diffuse_color;
    this->specular_color = specular_color;
    this->ambient_color = ambient_color;
    this->shininess = shininess;
}

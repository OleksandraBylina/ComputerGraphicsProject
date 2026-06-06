//
// Created by Олександра Биліна on 26.05.2026.
//

#ifndef COMPUTERGRAPHICSCPP_MATERIAL_H
#define COMPUTERGRAPHICSCPP_MATERIAL_H


#include <glm/glm.hpp>



class Material {
public:
    glm::vec3 diffuse_color;
    glm::vec3 specular_color;
    glm::vec3 ambient_color;
    float shininess;

    Material();
    Material(glm::vec3 diffuse_color, glm::vec3 specular_color, glm::vec3 ambient_color, float shininess);
};






#endif //COMPUTERGRAPHICSCPP_MATERIAL_H
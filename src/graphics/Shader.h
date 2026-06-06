//
// Created by Олександра Биліна on 26.05.2026.
//

#ifndef COMPUTERGRAPHICSCPP_SHADER_H
#define COMPUTERGRAPHICSCPP_SHADER_H
//
// Created by Олександра Биліна on 26.05.2026.
//

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
    GLuint ID;
    Shader(const std::string& vertex_path, const std::string& fragment_path);
    void use();
    void set_bool(const std::string& name, bool value);
    void set_int(const std::string& name, int value);
    void set_float(const std::string& name, float value);
    void set_vec3(const std::string& name, const glm::vec3& value);
    void set_mat3(const std::string& name, const glm::mat3& value);
    void set_mat4(const std::string& name, const glm::mat4& value);

private:
    std::string read_file(const std::string& path);
    void check_compile_errors(GLuint object, const std::string& type);
};

#endif //COMPUTERGRAPHICSCPP_SHADER_H


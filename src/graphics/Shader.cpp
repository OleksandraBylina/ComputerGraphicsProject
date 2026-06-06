//
// Created by Олександра Биліна on 26.05.2026.
//

#include "Shader.h"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const std::string& vertex_path, const std::string& fragment_path) {
    std::string vertex_code = read_file(vertex_path);
    std::string fragment_code = read_file(fragment_path);
    const char* vertex_source = vertex_code.c_str();
    const char* fragment_source = fragment_code.c_str();
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_source, nullptr);
    glCompileShader(vertex_shader);
    check_compile_errors(vertex_shader, "VERTEX");
    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_source, nullptr);
    glCompileShader(fragment_shader);
    check_compile_errors(fragment_shader, "FRAGMENT");
    ID = glCreateProgram();
    glAttachShader(ID, vertex_shader);
    glAttachShader(ID, fragment_shader);
    glLinkProgram(ID);
    check_compile_errors(ID, "PROGRAM");
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
}

std::string Shader::read_file(const std::string& path) {
    std::ifstream file(path);

    if (!file.is_open()) {
        std::cout << "Failed to open shader file: " << path << std::endl;
        return "";
    }

    std::stringstream stream;
    stream << file.rdbuf();

    return stream.str();
}

void Shader::use() {
    glUseProgram(ID);
}

void Shader::set_bool(const std::string& name, bool value) {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::set_int(const std::string& name, int value) {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::set_float(const std::string& name, float value) {
    glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::set_vec3(const std::string& name, const glm::vec3& value) {
    glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, glm::value_ptr(value));
}

void Shader::set_mat3(const std::string& name, const glm::mat3& value) {
    glUniformMatrix3fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::set_mat4(const std::string& name, const glm::mat4& value) {
    glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::check_compile_errors(GLuint object, const std::string& type) {
    GLint success;
    GLchar info_log[1024];

    if (type != "PROGRAM") {
        glGetShaderiv(object, GL_COMPILE_STATUS, &success);

        if (!success) {
            glGetShaderInfoLog(object, 1024, nullptr, info_log);
            std::cout << "Shader compilation error: " << type << std::endl;
            std::cout << info_log << std::endl;
        }
    }
    else {
        glGetProgramiv(object, GL_LINK_STATUS, &success);

        if (!success) {
            glGetProgramInfoLog(object, 1024, nullptr, info_log);
            std::cout << "Shader linking error: " << type << std::endl;
            std::cout << info_log << std::endl;
        }
    }
}
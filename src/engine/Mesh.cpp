//
// Created by Олександра Биліна on 26.05.2026.
//
//
// Created by Олександра Биліна on 26.05.2026.
//

#include "Mesh.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Mesh::Mesh(const std::vector<Vertex> &vertices, const std::vector<unsigned int> &indices) {
    this->vertices = vertices;
    this->indices = indices;
    this->local_transform = glm::mat4(1.0f);
    this->texture_id = 0;
    this->material = Material();
    this->has_texture = false;
    make_buffers();
}

void Mesh::make_buffers() {
    glGenVertexArrays(1, &VAO); // which vbo and vao are used; where are pos, tex_coords and normals in vertice from constructor
    glGenBuffers(1, &VBO); // has vertice data
    glGenBuffers(1, &EBO); // has indeces
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW); // send data to opengl
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);

}

void Mesh::draw(Shader& shader, const glm::mat4& parent_transform) const
{
    glm::mat4 final_transform = parent_transform * local_transform;
    shader.set_mat4("model", final_transform);
    glm::mat3 normal_matrix = glm::mat3(glm::transpose(glm::inverse(final_transform)));
    shader.set_mat3("normalMatrix", normal_matrix);

    shader.set_vec3("material.diffuse_color", material.diffuse_color);
    shader.set_vec3("material.specular_color", material.specular_color);
    shader.set_vec3("material.ambient_color", material.ambient_color);
    shader.set_float("material.shininess", material.shininess);

    shader.set_bool("material.has_texture", has_texture);

    if (has_texture) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_id);
        shader.set_int("material.diffuse_texture", 0);
    }

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    if (has_texture) {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}

void Mesh::get_texture_id(const std::string& path) {
    glGenTextures(1, &texture_id);
    int width;
    int height;
    int channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cout << "Failed to load texture: " << path << std::endl;
        texture_id = 0;
        has_texture = false;
        return;
    }
    GLenum format = GL_RGB;
    if (channels == 1) {
        format = GL_RED;
    }
    else if (channels == 3) {
        format = GL_RGB;
    }
    else if (channels == 4) {
        format = GL_RGBA;
    }
    glBindTexture(GL_TEXTURE_2D, texture_id);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    has_texture = true;
    std::cout << "Texture loaded: " << path << std::endl;
    std::cout << "texture_id = " << texture_id << std::endl;
    std::cout << "size = " << width << "x" << height << std::endl;
    std::cout << "channels = " << channels << std::endl;
}
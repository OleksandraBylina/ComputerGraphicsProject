//
// Created by Олександра Биліна on 06.06.2026.
//

#include "Camera.h"

Camera::Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up) {
    this->position = position;
    this->front = glm::normalize(front);
    this->world_up = glm::normalize(up);
    this->right = glm::normalize(glm::cross(this->front, this->world_up));
    this->up = glm::normalize(glm::cross(this->right, this->front));
    this->yaw = -90.0f;
    this->pitch = 0.0f;
    this->movement_speed = 2.5f;
    this->mouse_sensitivity = 0.1f;
}

glm::mat4 Camera::get_view_matrix() {
    return glm::lookAt(position, position + front, up);
}

void Camera::process_keyboard(CameraMovement direction, float delta_time) {
    float velocity = movement_speed * delta_time;
    if (direction == FORWARD) {
        position += front * velocity;
    }

    if (direction == BACKWARD) {
        position -= front * velocity;
    }

    if (direction == LEFT) {
        position -= right * velocity;
    }

    if (direction == RIGHT) {
        position += right * velocity;
    }
}
void Camera::process_mouse_movement(float xoffset, float yoffset) {
    xoffset *= mouse_sensitivity;
    yoffset *= mouse_sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) {
        pitch = 89.0f;
    }

    if (pitch < -89.0f) {
        pitch = -89.0f;
    }

    update_camera_vectors();
}
void Camera::update_camera_vectors() {
    glm::vec3 new_front;

    new_front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    new_front.y = sin(glm::radians(pitch));
    new_front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    front = glm::normalize(new_front);
    right = glm::normalize(glm::cross(front, world_up));
    up = glm::normalize(glm::cross(right, front));
}
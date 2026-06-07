//
// Created by Олександра Биліна on 06.06.2026.
//

#ifndef COMPUTERGRAPHICSCPP_CAMERA_H
#define COMPUTERGRAPHICSCPP_CAMERA_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
enum CameraMovement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};
class Camera {
public:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 world_up;
    float yaw;
    float pitch;
    float movement_speed;
    float mouse_sensitivity;
    Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up);

    glm::mat4 get_view_matrix();

    void process_keyboard(CameraMovement direction, float delta_time);
    void process_mouse_movement(float xoffset, float yoffset);
private:
    void update_camera_vectors();
};

#endif //COMPUTERGRAPHICSCPP_CAMERA_H
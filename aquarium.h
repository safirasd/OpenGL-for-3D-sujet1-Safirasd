#ifndef AQUARIUM_H
#define AQUARIUM_H

#include <iostream>
#include <vector>
#include "poisson.h"
#include "glm/glm.hpp"
#include <GL/glew.h>
#include <GLFW/glfw3.h>


class Aquarium
{
public:
    Aquarium(int n, glm::vec3 dimensions_aquarium);
    glm::vec3 get_dimensions();
    static std::vector<glm::vec3> get_murs();
    static std::vector<glm::vec2> get_uvb_murs();
    static std::vector<glm::vec3> get_eau();
    static std::vector<glm::vec2> get_uvb_eau();
    std::vector<Poisson> get_poissons();
    void update();
private:
    glm::vec3 dimensions_aquarium;
    std::vector<Poisson> liste_poissons;
};

#endif // AQUARIUM_H

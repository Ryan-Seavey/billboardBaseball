//
// Created by diogenes on 5/7/25.
//

#ifndef BASEBALL_HPP
#define BASEBALL_HPP

#include <raylib-cpp/raylib-cpp.hpp>

struct Baseball {
    raylib::Vector3 position;
    raylib::Vector3 velocity;

    void Update(float dt) {
        position += velocity * dt;
    }

    void Draw() const {
        DrawSphere(position, .1f, WHITE); // Small white sphere
    }
};


#endif //BASEBALL_HPP

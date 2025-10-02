#include <array>
#include <vector>
#include <iostream>
#include <glm/glm.hpp>



using Vec = glm::vec3;

template<class F>
Vec rk4(F&& f, const Vec& y, float dt) {
    Vec k1 = f(y);
    Vec k2 = f(y + 0.5f*dt*k1);
    Vec k3 = f(y + 0.5f*dt*k2);
    Vec k4 = f(y + dt*k3);
    return y + (dt/6.0f)*(k1+2.0f*k2 + 2.0f*k3 + k4);
}

int main() {
    const float sigma = 10.0f, rho = 28.0f, beta = 8.0f/3.0f;

    // [=] capture
    auto lorenz = [=](const Vec& r) -> Vec {
        return Vec {
            sigma * (r.y - r.x),
            r.x *   (rho - r.z) - r.y,
            r.x * r.y - beta*r.z
        };
    };

    Vec y = Vec(-8.0f, 8.0f, 27.0f);


    float dt = 1e-3f;

    for (int i = 0; i < 10; ++i) {
        y = rk4(lorenz, y, dt);
    std::cout << "inter: " << y.x << " " << y.y << " " << y.z << "\n";

    }

    std::cout << "final: " << y.x << " " << y.y << " " << y.z << "\n";
    return 0;

}



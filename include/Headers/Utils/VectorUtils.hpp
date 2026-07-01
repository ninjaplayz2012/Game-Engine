#include <vector>
#include "Headers/Vectors.hpp"

#define _USE_MATH_DEFINES
#include <math.h>

using std::vector;

namespace VectorUtils {
    vector<Vector2d> GenerateCircle(int Sides) {
        vector<Vector2d> Vertices{};
        Vertices.emplace_back(0.0f, 0.0f, 0.5f, 0.5f);
    
        for (int i = 0; i <= Sides; i++) {
            float X = cosf((i / (float)Sides) * 2.0f * static_cast<float>(M_PI));
            float Y = sinf((i / (float)Sides) * 2.0f * static_cast<float>(M_PI));
            Vertices.emplace_back(X, Y, (X + 1) / 2, (Y + 1) / 2);
        }
        
        return Vertices;
    }
};
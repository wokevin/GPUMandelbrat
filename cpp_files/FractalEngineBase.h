#ifndef FRACTAL_ENGINE_BASE_H
#define FRACTAL_ENGINE_BASE_H

#include <string>

class FractalEngineBase {
public:
    virtual ~FractalEngineBase() = default;

    virtual void Render() = 0; // Declare Render as a pure virtual function
    virtual std::string GetName() const { return name; } // Returns the protected `name`

protected:
    std::string name;
    int centerX = 0; // Changed from float to int
    int centerY = 0; // Changed from float to int
    int zoom = 5;    // Changed from float to int
    int maxIters = 10000;
    int imgX = 1900;
    int imgY = 1080;
    std::string colorHex = "#7851a9";

    virtual int RenderStep(int cx, int cy) = 0; // Updated parameter types to int
};

#endif // FRACTAL_ENGINE_BASE_H
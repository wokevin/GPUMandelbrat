#ifndef FRACTALENGINES_H
#define FRACTALENGINES_H

#include "FractalEngineBase.h"

class MandelbrotEngine : public FractalEngineBase {
public:
    MandelbrotEngine() { name = "Mandelbrot Engine"; }
    void Render() override;
    int RenderStep(int cx, int cy) override; // Declare RenderStep
};

class JuliaEngine : public FractalEngineBase {
public:
    JuliaEngine() { name = "Julia Engine"; }
    void Render() override;
    int RenderStep(int cx, int cy) override; // Declare RenderStep
};

class BurningShipEngine : public FractalEngineBase {
public:
    BurningShipEngine() { name = "Burning Ship Engine"; }
    void Render() override;
    int RenderStep(int cx, int cy) override; // Declare RenderStep
};

#endif // FRACTALENGINES_H
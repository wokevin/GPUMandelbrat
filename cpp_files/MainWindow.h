#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <vector>
#include <string>
#include "FractalViewModel.h"

class MainWindow {
public:
    MainWindow();

    void RenderButton_Click();
    void SaveAsMenuItem_Click();

private:
    FractalViewModel* viewModel;
    std::vector<std::string> engineList;

    void InitializeEngines();
};

#endif // MAINWINDOW_H
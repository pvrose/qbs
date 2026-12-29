#pragma once

#include <FL/Fl_Widget.H>

#include "QBS_data.h"

// This widget draws a half-pie chart for the QBS predictions
// There will be 4 sectors in the half-pie chart representing different QBS predictions
class QBS_pred_pie : public Fl_Widget {
public:
    QBS_pred_pie(int X, int Y, int W, int H, const char* L = 0);
    void draw() override;

    void set_predictions(const prediction_data& prediction, prediction_category_t category) {
        predictions_ = prediction;
        category_ = category;
        redraw();
    };

    prediction_data predictions_;
    prediction_category_t category_;
};
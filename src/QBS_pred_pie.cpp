#include "QBS_pred_pie.h"
#include "zc_fltk.h"

QBS_pred_pie::QBS_pred_pie(int X, int Y, int W, int H, const char* L)
    : Fl_Widget(X, Y, W, H, L)
{
}

void QBS_pred_pie::draw() {
    // Drawing code for the half-pie chart goes here
    // Use predictions_ to draw the half-pie chart
    // Get the fraction of each prediction from predictions_
    double total = 0.0;
    for (const auto& kv : predictions_.counts) {
        total += kv.second;
    }
    double spos = 180.0;
    int ix = 0;
    Fl_Color colours[] = {FL_GREEN, FL_YELLOW, COLOUR_ORANGE, FL_RED, FL_BLACK}; // Example colors for the sectors
    for (const auto& kv : predictions_.counts) {
        double fraction = (total > 0.0) ? (kv.second / total) : 0.0;
        // Use percentage to draw the corresponding sector of the half-pie chart
        double epos = spos - fraction * 180.0;
        fl_color(colours[ix % 5]); // Set the fill color for the highlighted sector
        fl_pie(x(), y(), w(), h() * 2, spos, epos); // Draw the highlighted sector
        if (ix == static_cast<int>(category_)) {
            // Draw a black border around the highlighted sector
            fl_color(FL_BLACK);
            fl_line_style(FL_SOLID, 2); // Set line style for the border
            fl_arc(x(), y(), w(), h() * 2, spos, epos); // Draw the border around the sector
            fl_line_style(FL_SOLID, 0); // Reset line style to default after drawing the border
        }

        spos = epos;
        ix++;
    }
}
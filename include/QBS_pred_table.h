// Prediction table for QBS data
// This displays the current value of QBS_data::prediction_ as a table of prediction categories and their counts

#pragma once

#include <ostream>

#include "FL/Fl_Table.h"

class QBS_data;
class QBS_window;

class QBS_pred_table : public Fl_Table {
public:
    QBS_pred_table(int X, int Y, int W, int H, const char* L);
    ~QBS_pred_table();

    // inherited from Fl_Table
    virtual void draw_cell(TableContext context, int R = 0, int C = 0, int X = 0, int Y = 0,
        int W = 0, int H = 0);

    void call(std::string callsign) {
        callsign_ = callsign;
    }

private:
    QBS_window* win_;
    QBS_data* data_;
    std::string callsign_;

};

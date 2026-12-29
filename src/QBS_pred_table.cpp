#include "QBS_pred_table.h"
#include "QBS_window.h"
#include "QBS_data.h"

QBS_pred_table::QBS_pred_table(int X, int Y, int W, int H, const char* L) :
    Fl_Table(X, Y, W, H, L)
{
    win_ = zc::ancestor_view<QBS_window>(this);
    data_ = win_->data_;
    rows(6);
    cols(2);
    row_height_all(ROW_HEIGHT);
    col_header(true);
    col_width_all(tow / cols());
    end();
}
QBS_pred_table::~QBS_pred_table() {

}

// inherited from Fl_Table
void QBS_pred_table::draw_cell(TableContext context, int R, int C, int X, int Y, int W, int H) {
    prediction_category_t cat = data_->get_prediction_category(callsign_);

    switch (context) {
    case CONTEXT_STARTPAGE:
        fl_font(0, FL_NORMAL_SIZE);
        // Clear the table before drawing
        fl_color(FL_BACKGROUND_COLOR);
        fl_rectf(X, Y, W, H);
        break;

    case CONTEXT_COL_HEADER:
        // put field header text into header (top-most row)
        fl_push_clip(X, Y, W, H);
        fl_color(FL_FOREGROUND_COLOR);
        switch (C) {
        case 0:
            fl_draw("Category", X, Y, W, H, FL_ALIGN_CENTER);
            break;
        case 1:
            fl_draw("Cards", X, Y, W, H, FL_ALIGN_CENTER);
            break;  
        }
        fl_pop_clip();
        break;

    case CONTEXT_CELL: {
        fl_push_clip(X, Y, W, H);
        if (cat == (prediction_category_t)R)
            fl_color(FL_RED);
        else
            fl_color(FL_FOREGROUND_COLOR);
        char txt[32];
        Fl_Align align = FL_ALIGN_LEFT;
        switch (C) {
        case 0:
            switch (R) {
            case 0:
                strcpy(txt, "Probably");
                break;
            case 1:
                strcpy(txt, "Possible");
                break;
            case 2:
                strcpy(txt, "Unlikely");
                break;
            case 3:
                strcpy(txt, "No");
                break;
            case 4:
                strcpy(txt, "New call");
                break;
            case 5:
                strcpy(txt, "Total");
                break;
            }
            align = FL_ALIGN_LEFT;
            break;
        case 1:
            switch (R) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                    snprintf(txt, sizeof(txt), "%0d", data_->prediction().counts[(prediction_category_t)R]);
                    break;
                case 5:
                    snprintf(txt, sizeof(txt), "%0d", data_->prediction().total());
                    break;
            }
            align = FL_ALIGN_RIGHT;
            break;
        }
        fl_draw(txt, X, Y, W, H, align);
        fl_pop_clip();
        break;
    }
    default:
        break;
    }
}

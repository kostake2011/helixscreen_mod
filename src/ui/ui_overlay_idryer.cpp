#include "ui_overlay_idryer.h"
#include "ui_helpers.h"
#include <cstdio>

namespace helix {

IdryerOverlay::IdryerOverlay(IMoonrakerAPI* api) : api_(api) {}

IdryerOverlay::~IdryerOverlay() = default;

void IdryerOverlay::init_subjects() {
    // Пока пусто — позже добавим subjects для живых данных
}

void IdryerOverlay::register_callbacks() {
    register_xml_callbacks({
        {"on_idryer_temp_minus", [](lv_event_t*) {
            auto& o = get_global_idryer_overlay();
            o.set_temp_ = std::max(30, o.set_temp_ - 5);
            if (o.temp_set_label_)
                lv_label_set_text_fmt(o.temp_set_label_, "%d", o.set_temp_);
        }},
        {"on_idryer_temp_plus", [](lv_event_t*) {
            auto& o = get_global_idryer_overlay();
            o.set_temp_ = std::min(80, o.set_temp_ + 5);
            if (o.temp_set_label_)
                lv_label_set_text_fmt(o.temp_set_label_, "%d", o.set_temp_);
        }},
        {"on_idryer_time_minus", [](lv_event_t*) {
            auto& o = get_global_idryer_overlay();
            o.set_time_min_ = std::max(15, o.set_time_min_ - 15);
            if (o.time_set_label_)
                lv_label_set_text_fmt(o.time_set_label_, "%d", o.set_time_min_);
        }},
        {"on_idryer_time_plus", [](lv_event_t*) {
            auto& o = get_global_idryer_overlay();
            o.set_time_min_ = std::min(720, o.set_time_min_ + 15);
            if (o.time_set_label_)
                lv_label_set_text_fmt(o.time_set_label_, "%d", o.set_time_min_);
        }},
        {"on_idryer_start", [](lv_event_t*) {
            get_global_idryer_overlay().send_start();
        }},
        {"on_idryer_stop", [](lv_event_t*) {
            get_global_idryer_overlay().send_stop();
        }},
        {"on_idryer_toggle_damper", [](lv_event_t*) {
            get_global_idryer_overlay().toggle_damper();
        }},
    });
}

lv_obj_t* IdryerOverlay::create(lv_obj_t* parent) {
    if (!create_overlay_from_xml(parent, xml_component())) {
        return nullptr;
    }

    status_label_         = helix::ui::find_required(overlay_root_, "status_label", get_name());
    time_remaining_label_ = helix::ui::find_required(overlay_root_, "time_remaining_label", get_name());
    progress_bar_         = helix::ui::find_required(overlay_root_, "progress_bar", get_name());
    temp_current_         = helix::ui::find_required(overlay_root_, "temp_current", get_name());
    temp_target_label_    = helix::ui::find_required(overlay_root_, "temp_target_label", get_name());
    humidity_current_     = helix::ui::find_required(overlay_root_, "humidity_current", get_name());
    temp_set_label_       = helix::ui::find_required(overlay_root_, "temp_set_label", get_name());
    time_set_label_       = helix::ui::find_required(overlay_root_, "time_set_label", get_name());
    heater_label_         = helix::ui::find_required(overlay_root_, "heater_label", get_name());
    fan_label_            = helix::ui::find_required(overlay_root_, "fan_label", get_name());
    damper_label_         = helix::ui::find_required(overlay_root_, "damper_label", get_name());

    return overlay_root_;
}

void IdryerOverlay::on_activate() {
    OverlayBase::on_activate();
    // Позже здесь будет синхронизация с принтером
}

void IdryerOverlay::send_start() {
    if (!api_) return;
    char cmd[128];
    snprintf(cmd, sizeof(cmd),
             "DRY_U1 UNIT_TEMPERATURE=%d TIME=%d", set_temp_, set_time_min_);
    // api_->run_gcode(cmd);  // раскомментируешь, когда подключишь API
}

void IdryerOverlay::send_stop() {
    if (!api_) return;
    // api_->run_gcode("OFF_U1");
}

void IdryerOverlay::toggle_damper() {
    if (!api_) return;
    // Здесь будет переключение заслонки
}

IdryerOverlay& get_global_idryer_overlay() {
    return helix::lazy_global<IdryerOverlay>("IdryerOverlay", nullptr);
}

}  // namespace helix

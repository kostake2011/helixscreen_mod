#pragma once

#include "overlay_base.h"
#include "subject_manager.h"

namespace helix {

class IMoonrakerAPI;

class IdryerOverlay : public OverlayBase {
public:
    explicit IdryerOverlay(IMoonrakerAPI* api = nullptr);
    ~IdryerOverlay() override;

    void init_subjects() override;
    void register_callbacks() override;
    lv_obj_t* create(lv_obj_t* parent) override;
    const char* get_name() const override { return "iDryer"; }
    const char* xml_component() const override { return "idryer_overlay"; }
    bool destroy_on_close() const override { return true; }
    void on_activate() override;

private:
    void update_ui();
    void send_start();
    void send_stop();
    void toggle_damper();

    // Widgets
    lv_obj_t* status_label_ = nullptr;
    lv_obj_t* time_remaining_label_ = nullptr;
    lv_obj_t* progress_bar_ = nullptr;
    lv_obj_t* temp_current_ = nullptr;
    lv_obj_t* temp_target_label_ = nullptr;
    lv_obj_t* humidity_current_ = nullptr;
    lv_obj_t* temp_set_label_ = nullptr;
    lv_obj_t* time_set_label_ = nullptr;
    lv_obj_t* heater_label_ = nullptr;
    lv_obj_t* fan_label_ = nullptr;
    lv_obj_t* damper_label_ = nullptr;

    // State
    int set_temp_ = 60;
    int set_time_min_ = 240;

    SubjectManager subjects_;
    IMoonrakerAPI* api_ = nullptr;
};

IdryerOverlay& get_global_idryer_overlay();

}  // namespace helix

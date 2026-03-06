#include "InRace.h"
#include "rtc.h"
#include <stdio.h>

using namespace Page;

InRace::InRace()
    : timer(nullptr)
    , cumulativeUpdateTick(0)
{
}

InRace::~InRace()
{

}



void InRace::onCustomAttrConfig()
{
    LV_LOG_USER(__func__);
    SetCustomCacheEnable(true);
    SetCustomLoadAnimType(PageManager::LOAD_ANIM_OVER_BOTTOM, 1000, lv_anim_path_bounce);
}

void InRace::onViewLoad()
{
    LV_LOG_USER(__func__);

    View.Init(_root);
    //Model.InitKML();
    //UpdatePoints(FILE_LINE_NAME);

    AttachEvent(_root);

    Model.TickSave = Model.GetData();
}

void InRace::onViewDidLoad()
{
    LV_LOG_USER(__func__);
}

void InRace::onViewWillAppear()
{
    LV_LOG_USER(__func__);
    Param_t param;
    param.color = lv_color_white();
    param.time = 2000;

    PAGE_STASH_POP(param);

    lv_obj_set_style_bg_color(_root, param.color, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(_root, LV_OPA_COVER, LV_PART_MAIN);
    RTC_ResetCumulativeTime();
    cumulativeUpdateTick = 0;
    timer = lv_timer_create(onTimerUpdate, 1000, this);
    Update();
}

void InRace::onViewDidAppear()
{
    LV_LOG_USER(__func__);
}

void InRace::onViewWillDisappear()
{
    LV_LOG_USER(__func__);
}

void InRace::onViewDidDisappear()
{
    LV_LOG_USER(__func__);
    if (timer != nullptr)
    {
        lv_timer_del(timer);
        timer = nullptr;
    }
    cumulativeUpdateTick = 0;
}

void InRace::onViewUnload()
{
    LV_LOG_USER(__func__);
}

void InRace::onViewDidUnload()
{
    LV_LOG_USER(__func__);
}

void InRace::AttachEvent(lv_obj_t* obj)
{
    lv_obj_set_user_data(obj, this);
    lv_obj_add_event_cb(obj, onEvent, LV_EVENT_ALL, this);
}

void InRace::Update()
{
    UpdateBeijingTime();
    UpdateCumulativeTime();
}

void InRace::UpdateBeijingTime()
{
    Time_Data now = {0};

    RTC_GetTime(&now);

    if (View.dynamic_data.bj_Time != nullptr)
    {
        if (now.valid == 1)
        {
            char time_buf[8];
            snprintf(time_buf, sizeof(time_buf), "%02d:%02d", now.hour, now.minute);
            lv_label_set_text(View.dynamic_data.bj_Time, time_buf);
        }
        else
        {
            lv_label_set_text(View.dynamic_data.bj_Time, "--:--");
        }
    }
}

void InRace::UpdateCumulativeTime()
{
    Time_Data cumulative = {0};

    cumulative = Get_Cumulative_Time();

    if (View.dynamic_data.motion_dur != nullptr)
    {
        if (cumulative.valid == 1)
        {
            char cumulative_buf[12];
            snprintf(cumulative_buf, sizeof(cumulative_buf), "%02d:%02d:%02d",
                     cumulative.hour, cumulative.minute, cumulative.second);
            lv_label_set_text(View.dynamic_data.motion_dur, cumulative_buf);
        }
        else
        {
            lv_label_set_text(View.dynamic_data.motion_dur, "--:--:--");
        }
    }
}

void InRace::onTimerUpdate(lv_timer_t* timer)
{
    InRace* instance = (InRace*)timer->user_data;

    instance->Update();

}

void InRace::onEvent(lv_event_t* event)
{
    InRace* instance = (InRace*)lv_event_get_user_data(event);
    LV_ASSERT_NULL(instance);

    lv_obj_t* obj = lv_event_get_current_target(event);
    lv_event_code_t code = lv_event_get_code(event);

    if (obj == instance->_root)
    {
        if (code == LV_EVENT_SHORT_CLICKED || code == LV_EVENT_LEAVE)
        {
            instance->_Manager->Pop();
        }
    }
}

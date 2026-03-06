#ifndef __INRACE_PRESENTER_H
#define __INRACE_PRESENTER_H

#include "InRaceView.h"
#include "InRaceModel.h"
#include <stdint.h>

namespace Page
{

class InRace: public PageBase
{
public:
    typedef struct
    {
        uint16_t time;
        lv_color_t color;
    } Param_t;

public:
    InRace();
    virtual ~InRace();

    virtual void onCustomAttrConfig();
    virtual void onViewLoad();
    virtual void onViewDidLoad();
    virtual void onViewWillAppear();
    virtual void onViewDidAppear();
    virtual void onViewWillDisappear();
    virtual void onViewDidDisappear();
    virtual void onViewUnload();
    virtual void onViewDidUnload();

    void UpdatePoints(const char* file_path);

private:
    void Update();
    void UpdateBeijingTime();
    void UpdateCumulativeTime();
    void AttachEvent(lv_obj_t* obj);
    static void onTimerUpdate(lv_timer_t* timer);
    static void onEvent(lv_event_t* event);

private:
    InRaceView View;
    InRaceModel Model;
    lv_timer_t* timer;
    uint8_t cumulativeUpdateTick;
};

}

#endif

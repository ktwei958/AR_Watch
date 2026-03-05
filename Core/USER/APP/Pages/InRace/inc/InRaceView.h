#ifndef __INRACE_VIEW_H
#define __INRACE_VIEW_H

#include "Page.h"

//布局尺寸大小
#define WINDOW_W 320
#define WINDOW_H 240

#define TOP_LAYOUT_W 320
#define TOP_LAYOUT_H 66
#define MID_LAYOUT_W 320
#define MID_LAYOUT_H 120

//海拔轴测图布局
#define ALT_BOX_W 288
#define ALT_BOX_H 73

#define ALT_LAYOUT_W 280
#define ALT_LAYOUT_H 65
#define MID_LEFT_GAP 6
#define MID_RIGHT_GAP 28

#define LINE_LAYOUT_W 320
#define LINE_LAYOUT_H 6

#define BOTTOM_LAYOUT_W 320
#define BOTTOM_LAYOUT_H 48

//需要标记当前位置的容器，两端的间隔
#define CUR_PIN_LEFT_GAP 10
#define CUR_PIN_RIGHT_GAP 7


//进度条宽度，以及方块个数
#define RACE_BLOCK_COUNT 25
#define RACE_LENTH 152



//底部距离数据定位
#define POS_DISTANCEP_X -4
#define POS_DISTANCEP_Y 3

#define RECT_WIDTH  3
#define RECT_HEIGHT 4
#define RECT_GAP    3
#define RECT_PITCH  (RECT_WIDTH + RECT_GAP) // 步长：6



namespace Page
{

    class InRaceView
    {
    public:
        //初始化整体布局格局
        void InitLayout(lv_obj_t* root);
        void apply_ghost_config(lv_obj_t* obj, bool is_clip = true);         //辅助函数，用于创建空容器
        void InitStyle(lv_obj_t* root);                 //风格初始化


        void InitIndicator(lv_obj_t* parent);          //创建顶端进度条     
        void InitTOP(lv_obj_t* root);
        void InitMID(lv_obj_t* root); 
        void InitBOTTOM(lv_obj_t* root);

        void update_pin_marker(lv_obj_t* pin_anchor, lv_coord_t new_x, lv_coord_t new_y, lv_coord_t new_length);
        void InitChart(lv_obj_t* root);
        void Init(lv_obj_t* root);

    public:
        //整体布局，页面初始化后不再更新
        struct {
            //主布局
            lv_obj_t* main_layout;

            //顶端布局  两侧贴边，自动分配间隔
            lv_obj_t* top_layout;
            lv_obj_t* mid_layout;
            lv_obj_t* line_layout;          //分割线-渐消
            lv_obj_t* bottom_layout;

        }layout;


        struct
        {   
            //背景，顶部方框，海拔轴测图分割线
            lv_obj_t* background;
            lv_obj_t* top_box;
            lv_obj_t* mid_box;
            lv_obj_t* bottom_box;

            lv_obj_t* r_line;
            lv_obj_t* l_line;

            //方块渐变分割线
            lv_obj_t* fade_rects;

            //文字
            lv_obj_t* label_ddl_time;             //关门时间
            lv_obj_t* label_plan_time;            //计划时间
            lv_obj_t* label_act_time;             //预计时间
            lv_obj_t* label_bj_Time;              //北京时间
            lv_obj_t* label_motion_dur;           //运动时间

            //符号
            lv_obj_t* cur_pos_km;                  //当前路程的公里数，位置



            lv_obj_t* label_h_m;                  //小时分钟 符号
            lv_obj_t* label_percent;                //百分号

            lv_obj_t* label_colon_ddl;                //冒号，用两个方块
            lv_obj_t* label_colon_plan;                //冒号，用两个方块
            lv_obj_t* label_colon_act;                //冒号，用两个方块
            lv_obj_t* label_colon_bj;                //冒号，用两个方块

            //UI矢量图图标
            //爬升、下降、等强配速
            lv_obj_t* ui_ascend;                    //爬升图标
            lv_obj_t* ui_descend;                    //下降图标
            lv_obj_t* ui_eq_pace;                    //图标


        } ui_layout;


         //动态数据，需要实时动态更新
        struct
        {
            //剩余的距离、爬升下降
            lv_obj_t* remDistance;
            lv_obj_t* remAscend;
            lv_obj_t* remDescend;

            //总的进度百分比
            lv_obj_t* raceBlock[RACE_BLOCK_COUNT];             //总的进度条
            lv_obj_t* curProg_pin;         //标记进度条
            lv_obj_t* curProg_percent;      //进度数字

            lv_obj_t* act_time;             //预计时间
            lv_obj_t* bj_Time;              //北京时间
            lv_obj_t* motion_dur;         //运动时间-小时
            
            //等强配速
            lv_obj_t* eq_pace;
            lv_obj_t* label_act_time;       //预计达到时间
          
            //当前位置、预计补给
            lv_obj_t* pos_pin;               //标记当前位置
            lv_obj_t* pos_distance;          //当前位置的距离
            
            lv_obj_t* aid_pin;               //补给位置
            lv_obj_t* aid_supply_layout;    //补给UI布局，定位
            lv_obj_t* aid_supply;            //补给UI



        }dynamic_data;  


        //初始化数据，需要在每次切换CP点的时候更新
        struct
        {
            //CP点
            lv_obj_t* CP_index;

            //对应CP段的距离、海拔数据
            lv_obj_t* distance;

            //五个解析出来的海拔数据，极大极小值
            lv_obj_t* alt_max;
            lv_obj_t* alt_xd;
            lv_obj_t* alt_mid;
            lv_obj_t* alt_dm;
            lv_obj_t* alt_min;

            //时间
            lv_obj_t* ddl_time;                   //关门时间
            lv_obj_t* label_plan_time;            //计划时间

        }init_data;                                 //初始化数据

    private:
        struct 
        {
            lv_style_t ghost;       // 透明容器
            lv_style_t common;      // 功能容器
            lv_style_t box;         // 小方块样式
            
            lv_style_t val_8;       // 极小字体

            lv_style_t val_10;      // 小字体 
            lv_style_t val_10_w;    // 小字体 白色

            lv_style_t val_12;      // 中字体

            lv_style_t val_14;      // 大字体
            lv_style_t val_14_w;    // 白色字体

            lv_style_t val_20;      // 极大字体
        }style;

    };

    /* 自定义数据结构，附加在对象上 */
    typedef struct {
        uint16_t count;         /* 小正方形的总数 */
        lv_color_t* colors;     /* 存储每个小正方形颜色的数组 */
    } rect_row_data_t;

}

#endif // !__VIEW_H

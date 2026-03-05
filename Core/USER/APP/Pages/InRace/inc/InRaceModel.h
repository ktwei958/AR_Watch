#ifndef __INRACE_MODEL_H
#define __INRACE_MODEL_H

#include "lvgl/lvgl.h"
#define POINTCOUNT 500            //定义每次刷新的经纬度点


#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <float.h>
#include <ctype.h>
#include <math.h>
#include <cctype>
//#include "KML_Parser.h"

/* ================== 一、系统配置与常量定义 ================== */

/* 读取缓冲区大小：
 * 4KB 是常见的磁盘块大小，能保证较高的 I/O 效率。
 * 如果内存极度紧张，可降至 512 字节，但会增加 SD 卡/Flash 的读写次数。
 */
#define READ_BUF_SIZE       4096

 /* LineString 内存缓存点数：
  * 为了避免每解析一个点就写一次文件（导致 I/O 瓶颈），
  * 我们在内存中积攒 128 个点（约 128 * 12 = 1.5KB）后再批量写入。
  */
#define LINE_CACHE_SIZE     128

  /* 缓冲区限制：防止恶意的超长标签或数字导致内存溢出 */
#define TAG_BUF_SIZE        64      // 足够容纳 "LineString", "coordinates" 等
#define NUM_BUF_SIZE        32      // 足够容纳高精度浮点数如 "-123.12345678"

#define MAX_CP_COUNT        64   //最大支持CP点个数
/* 判定重合的阈值 (度)，2e-4f约为 25-32m米 */
#define SPLIT_THRESHOLD     2e-4f

#define  MIN_SEGMENT_COUNT 200 //每个分段的最小点数数量

#define MAX_POINTS_PER_SEGMENT 3000 //每个分段的最大点数数量

/* 临时文件名 */
#define FILE_POINT_NAME     "C:\\Users\\zrh\\Desktop\\X-TRACK-2.7\\Software\\X-Track\\USER\\App\\Resource\\Track\\point_temp.bin"
#define FILE_LINE_NAME      "C:\\Users\\zrh\\Desktop\\X-TRACK-2.7\\Software\\X-Track\\USER\\App\\Resource\\Track\\line_temp.bin"
#define FILE_LINE_FILTERED_NAME     "C:\\Users\\zrh\\Desktop\\X-TRACK-2.7\\Software\\X-Track\\USER\\App\\Resource\\Track\\line_temp_filter.bin"

/***-----------定义计算参数---------------****/
#define EARTH_R  6371000.0f         //地球半径，单位为米
#define GAP_DISTANCE 5.0f           //计算两点间距离，避免密集点，单位为米
#define GRADE_DISTANCE 0.07f        //坡度阈值，用于判断计算3D距离还是2D距离

namespace Page
{

class InRaceModel
{
public:
    uint32_t TickSave;
    uint32_t GetData();

    //定义的解析的经纬度数据
    typedef struct {
        float lon; // 经度
        float lat; // 纬度
        float alt; // 海拔
    } GeoPoint;

    //定义解析的海拔数据，转化为对应屏幕的经纬度数据，用于绘制海拔轴测图
    typedef struct {
        float min_pos;
        float max_pos;
    }PointPos;

    //分段距离、爬升、下降数据
    float SubDistance;            //单位KM
    float SublAscent;              //分段爬升
    float SubDescent;             //分段下降

    //总的距离、爬升、下降数据
    float TotalDistance;            //单位KM
    float TotalAscent;              //总的爬升
    float TotalDescent;             //总的下降

    void InitKML(const char* kml_file_path = "C:\\Users\\zrh\\Desktop\\X-TRACK-2.7\\Software\\X-Track\\USER\\App\\Resource\\Track\\guangzhou100.kml");    //初始化解析经纬度数据，并储存到.bin文件中来
    void InitData(const char* file_path = FILE_LINE_NAME);                                                                                                //初始化数据，计算总的距离、爬升、以及下降
   
    float GetDistance(float lat1, float lon1, float alt1, float lat2, float lon2, float alt2);                                                            //计算两经纬度之间的距离（自处理2D/3D距离），可用于后续累积距离
    float GetFluctuations(float lat1, float lon1, float alt1, float lat2, float lon2, float alt2);                                                        //计算爬升/下降，可用于后续累积


private:

};

}

#endif

#include "InRaceView.h"
#include <stdarg.h>
#include <stdio.h>
#include <algorithm>  // std::max_element



using namespace Page;


/* --- 1. 总进程方块进度条，自定义绘制和内存清理回调 --- */
static void rect_row_event_cb(lv_event_t* e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t* obj = lv_event_get_target(e);
	rect_row_data_t* data = (rect_row_data_t*)lv_event_get_user_data(e);

	if (code == LV_EVENT_DRAW_MAIN) {
		/* 获取底层绘制上下文 */
		lv_draw_ctx_t* draw_ctx = lv_event_get_draw_ctx(e);

		/* 初始化画笔描述符 */
		lv_draw_rect_dsc_t rect_dsc;
		lv_draw_rect_dsc_init(&rect_dsc);
		rect_dsc.bg_opa = LV_OPA_COVER;
		rect_dsc.radius = 0; /* 纯正方形，无圆角 */

		/* 遍历并绘制每一个小正方形 */
		for (uint16_t i = 0; i < data->count; i++) {
			rect_dsc.bg_color = data->colors[i]; /* 使用数组中保存的颜色 */

			/* 计算当前正方形的绝对屏幕坐标 */
			lv_area_t coords;
			coords.x1 = obj->coords.x1 + (i * RECT_PITCH);
			coords.y1 = obj->coords.y1;
			coords.x2 = coords.x1 + RECT_WIDTH - 1;
			coords.y2 = coords.y1 + RECT_HEIGHT - 1;

			/* 调用底层 API 绘制 */
			lv_draw_rect(draw_ctx, &rect_dsc, &coords);
		}
	}
	else if (code == LV_EVENT_DELETE) {
		/* 当对象被删除时，自动释放我们申请的内存，防止内存泄漏 */
		if (data) {
			if (data->colors) lv_mem_free(data->colors);
			lv_mem_free(data);
		}
	}
}
/* --- 2. 初始化生成方块函数 --- */
lv_obj_t* create_rect_row(lv_obj_t* parent, lv_coord_t total_width, lv_color_t default_color)
{
	/* 计算在这个宽度下能放下多少个正方形 */
	uint16_t count = (total_width + RECT_GAP) / RECT_PITCH;
	if (count == 0) return NULL;

	/* 申请并初始化数据结构 (加上强转以支持 C++) */
	rect_row_data_t* data = (rect_row_data_t*)lv_mem_alloc(sizeof(rect_row_data_t));
	data->count = count;
	data->colors = (lv_color_t*)lv_mem_alloc(count * sizeof(lv_color_t));

	/* 设置默认颜色 */
	for (uint16_t i = 0; i < count; i++) {
		data->colors[i] = default_color;
	}

	/* 创建基础对象 */
	lv_obj_t* obj = lv_obj_create(parent);

	/* 补上这一行！将分配的数据结构挂载到对象的 user_data 上  */
	obj->user_data = data;

	/* 移除基础对象的默认背景、边框和滚动条，让它变成一个纯透明的容器 */
	lv_obj_remove_style_all(obj);

	/* 设置对象的总尺寸（高度固定为4） */
	lv_obj_set_size(obj, (count * RECT_PITCH) - RECT_GAP, RECT_HEIGHT);

	/* 绑定自定义事件和数据 */
	lv_obj_add_event_cb(obj, rect_row_event_cb, LV_EVENT_ALL, data);

	return obj;
}



/* --- 1. 冒号的底层绘制回调函数 --- */
static void colon_draw_cb(lv_event_t* e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t* obj = lv_event_get_target(e);

	if (code == LV_EVENT_DRAW_MAIN) {
		lv_draw_ctx_t* draw_ctx = lv_event_get_draw_ctx(e);

		lv_draw_rect_dsc_t rect_dsc;
		lv_draw_rect_dsc_init(&rect_dsc);
		rect_dsc.radius = 0; /* 纯直角 */
		rect_dsc.bg_opa = LV_OPA_COVER;

		/* 直接提取对象自带的背景色作为画笔颜色 */
		rect_dsc.bg_color = lv_obj_get_style_bg_color(obj, 0);

		/* 获取对象的边长尺寸和绝对坐标 */
		lv_coord_t size = lv_obj_get_width(obj);
		lv_area_t obj_coords = obj->coords;

		/* 画上半部分正方体 (位于对象顶部) */
		lv_area_t top_rect;
		top_rect.x1 = obj_coords.x1;
		top_rect.x2 = obj_coords.x1 + size - 1;
		top_rect.y1 = obj_coords.y1;
		top_rect.y2 = obj_coords.y1 + size - 1;
		lv_draw_rect(draw_ctx, &rect_dsc, &top_rect);

		/* 画下半部分正方体 (位于对象底部) */
		lv_area_t bottom_rect;
		bottom_rect.x1 = obj_coords.x1;
		bottom_rect.x2 = obj_coords.x1 + size - 1;
		bottom_rect.y1 = obj_coords.y2 - size + 1; /* 从底部往上推一个 size 的高度 */
		bottom_rect.y2 = obj_coords.y2;
		lv_draw_rect(draw_ctx, &rect_dsc, &bottom_rect);
	}
}
/* --- 2. 极致省内存的冒号创建函数 --- */
lv_obj_t* create_colon_icon(lv_obj_t* parent, lv_coord_t size, lv_color_t color)
{
	/* 全局只占用 1 个基础对象的内存 */
	lv_obj_t* obj = lv_obj_create(parent);

	/* 扒光默认样式，让其完全透明 */
	lv_obj_remove_style_all(obj);

	/* 设置总尺寸：宽度为 size，高度为 4倍的size (上1 + 中空2 + 下1 = 4) */
	lv_obj_set_size(obj, size, size * 4);

	/* 借用 LVGL 原生的背景色属性来存储你传入的颜色 */
	lv_obj_set_style_bg_color(obj, color, 0);

	/* 拦截绘制事件，接管界面的渲染 */
	lv_obj_add_event_cb(obj, colon_draw_cb, LV_EVENT_ALL, NULL);

	return obj;
}



/* --- 1. 方块分割线 绘制回调函数 --- */
static void fade_rect_row_draw_cb(lv_event_t* e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t* obj = lv_event_get_target(e);

	/* 只拦截主绘制事件 */
	if (code == LV_EVENT_DRAW_MAIN) {
		lv_draw_ctx_t* draw_ctx = lv_event_get_draw_ctx(e);

		lv_draw_rect_dsc_t rect_dsc;
		lv_draw_rect_dsc_init(&rect_dsc);
		rect_dsc.radius = 0;

		/* 直接读取我们在创建时赋予这个对象的原生背景颜色 */
		rect_dsc.bg_color = lv_obj_get_style_bg_color(obj, 0);

		/* 根据对象当前的总宽度，实时计算出能画多少个小正方形 */
		lv_coord_t obj_w = lv_obj_get_width(obj);
		uint16_t count = (obj_w + RECT_GAP) / RECT_PITCH;

		/* 遍历并绘制 */
		for (uint16_t i = 0; i < count; i++) {

			/*  动态计算透明度 (从左到右 0 -> 255)  */
			if (count > 1) {
				rect_dsc.bg_opa = (i * 255) / (count - 1);
			}
			else {
				rect_dsc.bg_opa = LV_OPA_COVER;
			}

			/* 计算当前小正方形的绝对坐标 */
			lv_area_t coords;
			coords.x1 = obj->coords.x1 + (i * RECT_PITCH);
			coords.y1 = obj->coords.y1;
			coords.x2 = coords.x1 + RECT_WIDTH - 1;
			coords.y2 = coords.y1 + RECT_HEIGHT - 1;

			/* 调用底层画笔绘制 */
			lv_draw_rect(draw_ctx, &rect_dsc, &coords);
		}
	}
}
/* --- 2. 创建函数 --- */
lv_obj_t* create_fade_rect_row(lv_obj_t* parent, lv_coord_t total_width, lv_color_t color)
{
	/* 创建基础画布对象 */
	lv_obj_t* obj = lv_obj_create(parent);
	lv_obj_remove_style_all(obj);

	/* 巧妙利用对象的原生样式来存储你想要的颜色，省去了结构体 */
	lv_obj_set_style_bg_color(obj, color, 0);

	/* 根据你输入的宽度，精准修正容器的实际大小 */
	uint16_t count = (total_width + RECT_GAP) / RECT_PITCH;
	lv_coord_t real_width = (count * RECT_PITCH) - RECT_GAP;
	lv_obj_set_size(obj, real_width, RECT_HEIGHT);

	/* 绑定绘制事件 */
	lv_obj_add_event_cb(obj, fade_rect_row_draw_cb, LV_EVENT_ALL, NULL);

	return obj;
}
/* ----- 3.获取这行正方形的总个数 ------*/
uint16_t get_rect_count(lv_obj_t* obj)
{
	/* 安全检查：确保对象和数据都不为空 */
	if (obj == NULL || obj->user_data == NULL) {
		return 0;
	}

	/* 提取绑定的数据结构 */
	rect_row_data_t* data = (rect_row_data_t*)obj->user_data;

	/* 返回之前计算好的总数 */
	return data->count;
}
/* --- 4. 根据索引独立修改颜色的函数 --- */
void set_rect_color_by_index(lv_obj_t* obj, uint16_t index, lv_color_t new_color)
{
	/* 获取绑定的数据 */
	rect_row_data_t* data = (rect_row_data_t*)obj->user_data;

	/* 安全检查：确保索引没有越界 */
	if (data == NULL || index >= data->count) return;

	/* 如果颜色确实发生了变化，则更新颜色并请求重绘 */
	if (data->colors[index].full != new_color.full) {
		data->colors[index] = new_color;

		/* 通知 LVGL 该对象需要重新绘制 */
		lv_obj_invalidate(obj);
	}
}


/* --- 创建海拔轴测图分割线 --- */
void create_separator_lines(lv_obj_t* root, int line_count = 5, int line_gap = 16, int start_bottom_offset = 0)
{
	/* 1. 静态样式防漏水处理
	 * (注意：如果函数被多次调用，lv_style_init 重复执行会导致内存泄漏，必须加一个标志位保护) */
	static lv_style_t style_line;
	static bool style_inited = false;

	if (!style_inited) {
		lv_style_init(&style_line);
		lv_style_set_bg_color(&style_line, lv_color_hex(0x333333));
		lv_style_set_bg_opa(&style_line, LV_OPA_COVER);
		style_inited = true;
	}

	/* 2. 循环创建 5 条线 */
	for (int i = 0; i < line_count; i++) {
		/* 在内部直接创建局部指针即可 */
		lv_obj_t* line_obj = lv_obj_create(root);

		/* 推荐的顺序：先扒光样式 -> 再加自定义样式 -> 再设尺寸 -> 最后对齐 */
		lv_obj_remove_style_all(line_obj);
		lv_obj_add_style(line_obj, &style_line, 0);

		lv_obj_set_size(line_obj, WINDOW_W, 1);

		/*  核心算法：计算向上的 Y 偏移量  */
		/* 第一条线距离底部 20 像素 (即 -20)
		 * 第二条线距离底部 20 + 16 = 36 像素 (即 -36)
		 * 随着 i 增大，负值越来越大，线条就越画越高！*/
		lv_coord_t y_offset = -(start_bottom_offset + (i * line_gap));

		/* 直接在 align 函数里一步到位，以底部中间为基准点，套用计算好的负数偏移量 */
		lv_obj_align(line_obj, LV_ALIGN_BOTTOM_MID, 0, y_offset);
	}
}
/* --- 创建渐变线函数 --- */
lv_obj_t* create_vertical_fade_line(lv_obj_t* parent, lv_coord_t width, lv_coord_t height)
{
	/* 1. 创建透明父容器包裹整条线 */
	lv_obj_t* cont = lv_obj_create(parent);
	lv_obj_remove_style_all(cont);
	lv_obj_set_size(cont, width, height);

	/* 精确计算高度，防止总高度为奇数时中间出现缝隙 */
	lv_coord_t top_h = height / 2;
	lv_coord_t bottom_h = height - top_h;

	/* --- 2. 制作上半部分 (从顶部的黑色 渐变到 底部的白色) --- */
	lv_obj_t* top_half = lv_obj_create(cont);
	lv_obj_remove_style_all(top_half);
	lv_obj_set_size(top_half, width, top_h);
	lv_obj_align(top_half, LV_ALIGN_TOP_MID, 0, 0);

	lv_obj_set_style_bg_opa(top_half, LV_OPA_COVER, 0);
	/* 在垂直渐变中：bg_color 是顶部颜色，bg_grad_color 是底部颜色 */
	lv_obj_set_style_bg_color(top_half, lv_color_hex(0x000000), 0);       /* 顶部端点：黑色 */
	lv_obj_set_style_bg_grad_color(top_half, lv_color_hex(0x6A6A6A), 0);  /* 底部(靠近中心)：白色 */
	lv_obj_set_style_bg_grad_dir(top_half, LV_GRAD_DIR_VER, 0);           /* 设置为垂直渐变 */

	/* --- 3. 制作下半部分 (从顶部的白色 渐变到 底部的黑色) --- */
	lv_obj_t* bottom_half = lv_obj_create(cont);
	lv_obj_remove_style_all(bottom_half);
	lv_obj_set_size(bottom_half, width, bottom_h);
	lv_obj_align(bottom_half, LV_ALIGN_BOTTOM_MID, 0, 0);

	lv_obj_set_style_bg_opa(bottom_half, LV_OPA_COVER, 0);
	/* 在垂直渐变中：bg_color 是顶部颜色，bg_grad_color 是底部颜色 */
	lv_obj_set_style_bg_color(bottom_half, lv_color_hex(0x6A6A6A), 0);    /* 顶部(靠近中心)：白色 */
	lv_obj_set_style_bg_grad_color(bottom_half, lv_color_hex(0x000000), 0); /* 底部端点：黑色 */
	lv_obj_set_style_bg_grad_dir(bottom_half, LV_GRAD_DIR_VER, 0);        /*  设置为垂直渐变 */

	return cont;
}



/**
 * @brief 创建一个渐变大头针 (支持朝上或朝下)
 * @param parent          父对象
 * @param circle_diameter 圆环的直径 (比如 12)
 * @param rect_width      下方/上方矩形的宽度 (比如 2)
 * @param initial_length  初始矩形的长度
 * @param x_pos           初始 X 坐标 (圆心)
 * @param y_pos           初始 Y 坐标 (圆心)
 * @param is_upward       true = 朝上的大头针，false = 朝下的大头针
 * @return lv_obj_t* 返回大头针的整体锚点对象
 */
lv_obj_t* create_pin_marker(lv_obj_t* parent, lv_coord_t circle_diameter, lv_coord_t rect_width, lv_coord_t initial_length, lv_coord_t x_pos, lv_coord_t y_pos, bool is_upward)
{
	/* 1. 核心锚点 (永远以圆心为原点 0x0) */
	lv_obj_t* pin_anchor = lv_obj_create(parent);
	lv_obj_remove_style_all(pin_anchor);
	lv_obj_set_size(pin_anchor, 0, 0);
	lv_obj_add_flag(pin_anchor, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
	lv_obj_set_pos(pin_anchor, x_pos, y_pos);

	/* 2. 渐变矩形 (垫在底层) */
	lv_obj_t* rect = lv_obj_create(pin_anchor);
	lv_obj_remove_style_all(rect);
	lv_obj_set_size(rect, rect_width, initial_length);
	lv_obj_set_style_bg_opa(rect, LV_OPA_50, 0);
	lv_obj_set_style_bg_grad_dir(rect, LV_GRAD_DIR_VER, 0); /* 渐变方向：竖直 */

	/*  根据方向设置对齐方式和渐变颜色  */
	if (is_upward) {
		/* 朝上的大头针：矩形的【底部】对齐到锚点 */
		lv_obj_align(rect, LV_ALIGN_BOTTOM_MID, 0, 0);

		/* LVGL 的竖直渐变永远是"从上到下"。
		 * 既然是朝上的大头针，靠近圆心(底部)要是白色，远离圆心(顶部)要是黑色 */
		lv_obj_set_style_bg_color(rect, lv_color_hex(0x000000), 0);      /* 顶部黑色 */
		lv_obj_set_style_bg_grad_color(rect, lv_color_hex(0xC3C3C3), 0); /* 底部白色 */
	}
	else {
		/* 朝下的大头针：矩形的【顶部】对齐到锚点 */
		lv_obj_align(rect, LV_ALIGN_TOP_MID, 0, 0);

		/* 靠近圆心(顶部)是白色，远离圆心(底部)是黑色 */
		lv_obj_set_style_bg_color(rect, lv_color_hex(0xC3C3C3), 0);      /* 顶部白色 */
		lv_obj_set_style_bg_grad_color(rect, lv_color_hex(0x000000), 0); /* 底部黑色 */
	}

	/* 3. 顶端黑心白边圆环 (盖在矩形上面) */
	lv_obj_t* ring = lv_obj_create(pin_anchor);
	lv_obj_remove_style_all(ring);
	lv_obj_set_size(ring, circle_diameter, circle_diameter);
	lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, 0);

	lv_obj_set_style_bg_color(ring, lv_color_hex(0x353535), 0);
	lv_obj_set_style_bg_opa(ring, LV_OPA_COVER, 0);
	lv_obj_set_style_border_color(ring, lv_color_hex(0xFFFFFF), 0);
	lv_obj_set_style_border_width(ring, 2, 0);
	lv_obj_set_style_border_opa(ring, LV_OPA_COVER, 0);

	/* 无论朝上朝下，圆环永远居中对齐锚点 */
	lv_obj_align(ring, LV_ALIGN_CENTER, 0, 0);

	return pin_anchor;
}


//显示UI图标的函数
lv_obj_t* show_icon(lv_obj_t* parent, const void* img_src, lv_color_t color)
{
	if (parent == NULL) parent = lv_scr_act();   // 如果父对象为空，默认屏幕

	lv_obj_t* img = lv_img_create(parent);     // 创建图片对象
	lv_img_set_src(img, img_src);               // 设置图片源

	// 对 CF_ALPHA_4BIT 图片进行重着色
	lv_obj_set_style_img_recolor(img, color, 0);
	lv_obj_set_style_img_recolor_opa(img, LV_OPA_COVER, 0);

	return img;
}



#include <stdlib.h> /* 用于 rand() */
#include <math.h>   /* 用于 sin() 模拟平滑山峰 */

/* ========================================================================== */
/* ======================== 1. 宏定义与数据结构 ============================= */
/* ========================================================================== */


#define DATA_COUNT   1500  /* 模拟的海拔数据量 */

/* 预计算坐标的数据结构 (极致省内存，共占用约 590 字节) */
typedef struct {
	uint8_t y_top[ALT_LAYOUT_W];
	uint8_t y_bottom[ALT_LAYOUT_W];
	lv_color_t color;
} alt_chart_data_t;


/* ========================================================================== */
/* ======================== 2. 模拟数据生成器 =============================== */
/* ========================================================================== */

/**
 * @brief 生成逼真的模拟海拔数据
 * @param data 存放数据的数组指针
 * @param count 需要生成的数据个数
 */
void generate_simulated_altitude_data(int32_t* data, uint32_t count)
{
	for (uint32_t i = 0; i < count; i++) {
		/* 1. 基础海拔 500 米 */
		float base = 500.0f;

		/* 2. 宏观地形：用低频正弦波模拟连绵的大山峰 (振幅 300 米) */
		float mountain = 300.0f * sin((float)i * 0.005f);

		/* 3. 中观地形：用稍高频的正弦波模拟山腰的起伏 (振幅 100 米) */
		float hill = 100.0f * sin((float)i * 0.02f);

		/* 4. 微观地形：用随机数模拟局部的碎石和坑洼 (±10 米) */
		int noise = (rand() % 20) - 10;

		/* 组合成最终海拔 */
		data[i] = (int32_t)(base + mountain + hill) + noise;
	}
}


/* ========================================================================== */
/* ======================== 3. 海拔图底层绘制与算法 ========================= */
/* ========================================================================== */

/* 底层绘制回调 (极速渲染：无脑画 294 根竖线) */
static void alt_chart_draw_cb(lv_event_t* e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t* obj = lv_event_get_target(e);
	alt_chart_data_t* data = (alt_chart_data_t*)lv_event_get_user_data(e);

	if (code == LV_EVENT_DRAW_MAIN) {
		lv_draw_ctx_t* draw_ctx = lv_event_get_draw_ctx(e);

		lv_draw_rect_dsc_t line_dsc;
		lv_draw_rect_dsc_init(&line_dsc);
		line_dsc.bg_color = data->color;
		line_dsc.bg_opa = LV_OPA_COVER;
		line_dsc.radius = 0;

		lv_area_t obj_coords = obj->coords;

		/* 循环 294 次，画 294 根 1 像素宽的垂直线段 */
		for (int x = 0; x < ALT_LAYOUT_W; x++) {
			lv_area_t coords;
			coords.x1 = obj_coords.x1 + x;
			coords.x2 = coords.x1; /* 宽度 1 像素 */

			/* 从预计算数组中取出 Y 坐标 */
			coords.y1 = obj_coords.y1 + data->y_top[x];
			coords.y2 = obj_coords.y1 + data->y_bottom[x];

			lv_draw_rect(draw_ctx, &line_dsc, &coords);
		}
	}
	else if (code == LV_EVENT_DELETE) {
		if (data) lv_mem_free(data);
	}
}

/* 核心压缩与初始化函数 */
lv_obj_t* create_altitude_chart(lv_obj_t* parent, int32_t* alt_data, uint32_t count, lv_color_t color)
{
	if (count == 0 || alt_data == NULL) return NULL;

	/* 1. 寻找全局极大极小值 */
	int32_t global_min = alt_data[0];
	int32_t global_max = alt_data[0];
	for (uint32_t i = 1; i < count; i++) {
		if (alt_data[i] < global_min) global_min = alt_data[i];
		if (alt_data[i] > global_max) global_max = alt_data[i];
	}

	int32_t val_range = global_max - global_min;
	if (val_range == 0) val_range = 1;

	/* 2. 分配预计算坐标的内存 */
	alt_chart_data_t* chart_data = (alt_chart_data_t*)lv_mem_alloc(sizeof(alt_chart_data_t));
	chart_data->color = color;

	/* 3. Min-Max Decimation (极值抽取压缩算法) */
	int32_t max_y = ALT_LAYOUT_H - 1;

	for (int x = 0; x < ALT_LAYOUT_W; x++) {
		/* 计算当前像素对应的数据区间 */
		uint32_t start_idx = (x * count) / ALT_LAYOUT_W;
		uint32_t end_idx = ((x + 1) * count) / ALT_LAYOUT_W;
		if (end_idx > count) end_idx = count;
		if (start_idx == end_idx) end_idx = start_idx + 1;

		/* 在区间内寻找局部极值 */
		int32_t local_min = alt_data[start_idx];
		int32_t local_max = alt_data[start_idx];
		for (uint32_t i = start_idx; i < end_idx; i++) {
			if (alt_data[i] < local_min) local_min = alt_data[i];
			if (alt_data[i] > local_max) local_max = alt_data[i];
		}

		/* 映射到屏幕坐标 */
		int32_t y_top = max_y - ((local_max - global_min) * max_y) / val_range;
		int32_t y_bottom = max_y - ((local_min - global_min) * max_y) / val_range;

		chart_data->y_top[x] = (uint8_t)y_top;
		chart_data->y_bottom[x] = (uint8_t)y_bottom;
	}

	/* 4. 创建对象 */
	lv_obj_t* obj = lv_obj_create(parent);
	lv_obj_remove_style_all(obj);
	lv_obj_set_size(obj, ALT_LAYOUT_W, ALT_LAYOUT_H);
	lv_obj_add_event_cb(obj, alt_chart_draw_cb, LV_EVENT_ALL, chart_data);

	return obj;
}


/* ========================================================================== */
/* ======================== 4. 界面组装主函数 =============================== */
/* ========================================================================== */

void build_altitude_ui(lv_obj_t* root)
{

	/* 2. 申请一块内存存放这 1500 个海拔数据 (占用 6KB 内存) */
	int32_t* my_alt_data = (int32_t*)lv_mem_alloc(DATA_COUNT * sizeof(int32_t));

	/* 3. 调用算法，瞬间生成 1500 个逼真的山峰起伏数据 */
	generate_simulated_altitude_data(my_alt_data, DATA_COUNT);

	/* 4. 创建海拔图 (设置线条为亮绿色 #00FF00) */
	lv_obj_t* my_chart = create_altitude_chart(root, my_alt_data, DATA_COUNT, lv_color_hex(0xFFFFFF));

	/* 5. 居中显示 */
	lv_obj_align(my_chart, LV_ALIGN_CENTER, 0, 0);

	/* 6. (可选) 数据已经提炼成预计算坐标了，这 1500 个原始数据如果不留着后续计算，可以直接释放 */
	lv_mem_free(my_alt_data);
}

/**
 * @brief 动态修改大头针的位置和矩形长度
 * @param pin_anchor      你之前创建的大头针锚点对象
 * @param new_x           新的 X 坐标 (圆心)
 * @param new_y           新的 Y 坐标 (圆心)
 * @param new_length      下方渐变矩形的新长度
 */
void InRaceView::update_pin_marker(lv_obj_t* pin_anchor, lv_coord_t new_x, lv_coord_t new_y, lv_coord_t new_length)
{
	if (pin_anchor == NULL) return;

	/* 1. 直接移动整个锚点，圆环和矩形就会乖乖跟着走 */
	lv_obj_set_pos(pin_anchor, new_x, new_y);

	/* 2. 获取底部的矩形，并单独修改它的长度 */
	/* 因为我们在创建时，第一个塞进锚点的是矩形，所以它的 index 是 0 */
	lv_obj_t* rect = lv_obj_get_child(pin_anchor, 0);
	if (rect != NULL) {
		lv_obj_set_height(rect, new_length);
	}
}


/*-------------初始化内容---------------------*/
void InRaceView::apply_ghost_config(lv_obj_t* obj,bool is_clip) {
	lv_obj_remove_style_all(obj);                // 1. 清空默认
	lv_obj_add_style(obj, &style.ghost, 0);     // 2. 应用幽灵样式 (内边距、透明等)

	//防止 滚动/点击
	lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_CHAIN);
	lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
	//统一处理滚动条
	lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
	//不允许内容超出容器
	lv_obj_set_style_clip_corner(obj, is_clip, 0);
}

void InRaceView::InitStyle(lv_obj_t* root) {

	// --- 1. 幽灵容器样式 (完全透明，用于纯布局骨架) ---
	lv_style_init(&style.ghost);
	lv_style_set_bg_opa(&style.ghost, LV_OPA_TRANSP); // 透明
	lv_style_set_border_width(&style.ghost, 0);      // 无边框
	lv_style_set_radius(&style.ghost, 0);            // 无圆角
	lv_style_set_pad_all(&style.ghost, 0);           // 零内边距
	lv_style_set_pad_row(&style.ghost, 0);           // 零行距
	lv_style_set_pad_column(&style.ghost, 0);        // 零列距

	// --- 2. 通用功能容器样式 (黑底灰边，用于显示模块) ---
	lv_style_init(&style.common);
	lv_style_set_bg_color(&style.common, lv_color_hex(0x000000));
	lv_style_set_bg_opa(&style.common, LV_OPA_COVER);
	lv_style_set_border_width(&style.common, 1);
	lv_style_set_border_color(&style.common, lv_color_hex(0x474747)); // 深灰边
	lv_style_set_radius(&style.common, 0);           // 微圆角
	lv_style_set_pad_all(&style.common, 0);

	// --- 3. 小方块样式 (纯灰色，用于进度条) ---
	lv_style_init(&style.box);
	lv_style_set_bg_color(&style.box, lv_color_hex(0x202020));
	lv_style_set_bg_opa(&style.box, LV_OPA_COVER);
	lv_style_set_border_width(&style.box, 0);
	lv_style_set_radius(&style.box, 0);           // 无圆角
	lv_style_set_pad_column(&style.box, 0);        // 零列距


	// --- 8号大小字体---
	lv_style_init(&style.val_8);
	lv_style_set_text_color(&style.val_8, lv_color_hex(0x999999));
	lv_style_set_text_font(&style.val_8, &lv_font_montserrat_8);

	// --- 10号大小字体 ---
	lv_style_init(&style.val_10);
	lv_style_set_text_color(&style.val_10, lv_color_hex(0x999999));
	lv_style_set_text_font(&style.val_10, &lv_font_montserrat_10);

	lv_style_init(&style.val_10_w);
	lv_style_set_text_color(&style.val_10_w, lv_color_hex(0xFFFFFF));
	lv_style_set_text_font(&style.val_10_w, &lv_font_montserrat_10);

	// --- 12号大小字体 ---
	lv_style_init(&style.val_12);
	lv_style_set_text_color(&style.val_12, lv_color_hex(0x999999));
	lv_style_set_text_font(&style.val_12, &lv_font_montserrat_12);

	// --- 14号大小字体 ---
	lv_style_init(&style.val_14);
	lv_style_set_text_color(&style.val_14, lv_color_hex(0x999999));
	lv_style_set_text_font(&style.val_14, &lv_font_montserrat_14);

	// --- 14号大小字体 白---
	lv_style_init(&style.val_14_w);
	lv_style_set_text_color(&style.val_14_w, lv_color_hex(0xFFFFFF));
	lv_style_set_text_font(&style.val_14_w, &lv_font_montserrat_14);

	// --- 20号大小字体 ---
	lv_style_init(&style.val_20);
	lv_style_set_text_color(&style.val_20, lv_color_hex(0x999999));
	lv_style_set_text_font(&style.val_20, &lv_font_montserrat_20);
}

void InRaceView::InitLayout(lv_obj_t* root) {
	/*----------------------创建主界面初始化布局--------------------------------*/
	layout.main_layout = lv_obj_create(root);

	//初始化样式
	apply_ghost_config(layout.main_layout);
	lv_obj_set_style_bg_color(layout.main_layout, lv_color_hex(0x000000), 0);
	lv_obj_set_style_bg_opa(layout.main_layout, LV_OPA_COVER, 0); // 必须设置 OPA，否则即便有颜色也是透明的

	lv_obj_set_size(layout.main_layout, WINDOW_W, WINDOW_H);
	lv_obj_center(layout.main_layout);

	// 设置流向为列 (Column)，即垂直排列
	lv_obj_set_flex_flow(layout.main_layout, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(layout.main_layout,LV_FLEX_ALIGN_SPACE_EVENLY,LV_FLEX_ALIGN_CENTER,LV_FLEX_ALIGN_CENTER);


	/*----------------------创建TOP，顶部布局--------------------------------*/
	layout.top_layout = lv_obj_create(layout.main_layout);

	/* 移除所有样式*/
	apply_ghost_config(layout.top_layout);

	/* 2. 设置容器固定大小 */
	lv_obj_set_size(layout.top_layout, TOP_LAYOUT_W, TOP_LAYOUT_H); // 故意设小一点，方便观察内容超出

	//垂直分配布局
	lv_obj_set_flex_flow(layout.top_layout, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(layout.top_layout, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
	


	/*----------------------创建MID，中间布局--------------------------------*/
	layout.mid_layout = lv_obj_create(layout.main_layout);

	/* 暂时保留边框和背景供观察 */
	apply_ghost_config(layout.mid_layout);
	/* 2. 设置容器固定大小 */
	lv_obj_set_size(layout.mid_layout, MID_LAYOUT_W, MID_LAYOUT_H); // 故意设小一点，方便观察内容超出
	lv_obj_set_style_pad_top(layout.mid_layout, 2, LV_PART_MAIN);	//距离顶部具有3个像素点的边界

	//设置布局
	lv_obj_set_flex_flow(layout.mid_layout, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(layout.mid_layout, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_SPACE_EVENLY);

	/*----绘制渐变垂直分割线----*/
	//右侧
	lv_obj_t* r_line_cont = lv_obj_create(layout.mid_layout);
	/* 初始化样式 */
	apply_ghost_config(r_line_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(r_line_cont, 2, MID_LAYOUT_H); // 故意设小一点，方便观察内容超出
	lv_obj_add_flag(r_line_cont, LV_OBJ_FLAG_IGNORE_LAYOUT); //不参与布局
	lv_obj_align(r_line_cont, LV_ALIGN_RIGHT_MID, -MID_RIGHT_GAP,0 );

	ui_layout.r_line = create_vertical_fade_line(r_line_cont, 2, MID_LAYOUT_H+10);
	lv_obj_align(ui_layout.r_line, LV_ALIGN_CENTER, 0,-5);

	//左侧
	lv_obj_t* l_line_cont = lv_obj_create(layout.mid_layout);
	/* 初始化样式 */
	apply_ghost_config(l_line_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(l_line_cont, 2, MID_LAYOUT_H); // 故意设小一点，方便观察内容超出
	lv_obj_add_flag(l_line_cont, LV_OBJ_FLAG_IGNORE_LAYOUT); //不参与布局
	lv_obj_align(l_line_cont, LV_ALIGN_LEFT_MID, MID_LEFT_GAP+int((ALT_BOX_W- ALT_LAYOUT_W)/2), 0);

	ui_layout.l_line = create_vertical_fade_line(l_line_cont, 2, ALT_LAYOUT_H+20);
	lv_obj_align(ui_layout.l_line, LV_ALIGN_CENTER, 0, 0);




	/*-------------------------------创建分割线---------------------------------*/
	/*创建分割线样式*/
	layout.line_layout = lv_obj_create(layout.main_layout);
	/* 移除所有样式*/
	apply_ghost_config(layout.line_layout);

	/* 2. 设置容器固定大小 */
	lv_obj_set_size(layout.line_layout, LINE_LAYOUT_W, LINE_LAYOUT_H); // 故意设小一点，方便观察内容超出

	//水平方块分割线
	ui_layout.fade_rects = create_fade_rect_row(layout.line_layout, 320, lv_color_hex(0x4C4C4C));
	lv_obj_align(ui_layout.fade_rects, LV_ALIGN_CENTER, 0, 0);





	/*----------------------创建BOTTOM，底部布局--------------------------------*/
	layout.bottom_layout = lv_obj_create(layout.main_layout);

	/* 暂时保留边框和背景供观察 */
	apply_ghost_config(layout.bottom_layout);

	/* 2. 设置容器固定大小 */
	lv_obj_set_size(layout.bottom_layout, BOTTOM_LAYOUT_W, BOTTOM_LAYOUT_H); // 故意设小一点，方便观察内容超出

	//设置布局
	lv_obj_set_flex_flow(layout.bottom_layout, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(layout.bottom_layout,LV_FLEX_ALIGN_SPACE_BETWEEN,LV_FLEX_ALIGN_SPACE_EVENLY,LV_FLEX_ALIGN_CENTER);

	lv_obj_set_style_pad_left(layout.bottom_layout, CUR_PIN_LEFT_GAP, 0);	//距离顶部具有3
	lv_obj_set_style_pad_right(layout.bottom_layout, CUR_PIN_RIGHT_GAP, 0);	//距离顶部具有3个像素点的边界

}

//初始化全程进度条
void InRaceView::InitIndicator(lv_obj_t* parent) {

	// 批量创建 N个方块
	for (int i = 0; i < RACE_BLOCK_COUNT; i++) {
		dynamic_data.raceBlock[i] = lv_obj_create(parent);

		lv_obj_remove_style_all(dynamic_data.raceBlock[i]);
		// 应用基础方块样式（黑底灰边等）
		lv_obj_add_style(dynamic_data.raceBlock[i], &style.box, 0);

		// 计算宽度：(100% / 20) 略微减去一点间隙，或者直接利用 SPACE_BETWEEN
		lv_obj_set_size(dynamic_data.raceBlock[i], 3, 5); // 假设宽8，高15
	}

	//创建指示器 (Indicator)
	dynamic_data.curProg_pin = lv_obj_create(parent);
	lv_obj_remove_style_all(dynamic_data.curProg_pin);
	lv_obj_add_style(dynamic_data.curProg_pin, &style.box, 0);
	lv_obj_set_style_bg_color(dynamic_data.curProg_pin, lv_color_hex(0x00BB5F),0);
	lv_obj_set_size(dynamic_data.curProg_pin,3,8);

	// 设置浮动标志，使其不受 Flex 布局约束
	lv_obj_add_flag(dynamic_data.curProg_pin, LV_OBJ_FLAG_FLOATING);
	// 设置初始位置 (在第一个方块上方)
	lv_obj_align(dynamic_data.curProg_pin, LV_ALIGN_BOTTOM_LEFT, 0, -2);
}
//初始化顶部内容
void InRaceView::InitTOP(lv_obj_t* root) {

	/*----------------顶部容器初始化数据------------------------*/
	lv_obj_t* top_cont = lv_obj_create(layout.top_layout);

	/* 初始化样式 */
	apply_ghost_config(top_cont,false);
	/* 设置容器固定大小 */
	lv_obj_set_size(top_cont, TOP_LAYOUT_W, 34); 
	/*设置容器布局方式*/
	lv_obj_set_flex_flow(top_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(top_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER);
	

	/*----------------北京时间初始化数据------------------------*/
	lv_obj_t* bjt_cont = lv_obj_create(top_cont);

	//移除所有样式
	apply_ghost_config(bjt_cont);
	//设置大小
	lv_obj_set_size(bjt_cont, 48, 48);

	// 设置流向为列 (Column)，即垂直排列
	lv_obj_set_flex_flow(bjt_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(bjt_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	// 北京时间数值
	dynamic_data.bj_Time = lv_label_create(bjt_cont);
	lv_obj_add_style(dynamic_data.bj_Time, &style.val_12, 0); // 专用 12 号大字
	lv_label_set_text(dynamic_data.bj_Time, "0:00");

	// 标题文本
	ui_layout.label_bj_Time = lv_label_create(bjt_cont);
	lv_obj_add_style(ui_layout.label_bj_Time, &style.val_10, 0); // 专用 10 号小字
	lv_label_set_text(ui_layout.label_bj_Time, "BJ-T");




	/*----------------中间容器------------------------*/

	lv_obj_t* core_data_cont = lv_obj_create(top_cont);

	//移除所有样式
	apply_ghost_config(core_data_cont);
	//设置容器大小.
	lv_obj_set_size(core_data_cont, 200, 42);

	// 设置流向为水平+竖直排列
	lv_obj_set_style_pad_top(core_data_cont, 2, 0);
	lv_obj_set_flex_flow(core_data_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(core_data_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);


	//添加占位
	lv_obj_t* core_null_cont = lv_obj_create(core_data_cont);
	apply_ghost_config(core_null_cont);
	lv_obj_set_size(core_null_cont, 200, 2);

	/*----------------距离、爬升、下降、进度条------------------------*/
	lv_obj_t* core_top_cont = lv_obj_create(core_data_cont);
	//移除所有样式
	apply_ghost_config(core_top_cont);
	//设置容器大小.样式
	lv_obj_set_size(core_top_cont, 200, 20);
	lv_obj_set_style_border_width(core_top_cont, 1, 0);
	lv_obj_set_style_border_color(core_top_cont, lv_color_hex(0x474747), 0);

	// 设置流向为水平+竖直排列、顶端对齐
	lv_obj_set_flex_flow(core_top_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(core_top_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER);


	/*------距离-------------*/
	lv_obj_t* distance_cont = lv_obj_create(core_top_cont);

	//移除所有样式
	apply_ghost_config(distance_cont);
	//设置容器大小
	lv_obj_set_size(distance_cont,52, 17);

	//设置水平布局
	lv_obj_set_flex_flow(distance_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(distance_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);
	
	//彻底消除子元素之间的间隔
	lv_obj_set_style_pad_column(distance_cont, 2,2); // 水平间距设为 0
	lv_obj_set_style_pad_row(distance_cont, 0,0);    // 垂直间距设为 0（如果有换行）
	
	//填充内容
	lv_obj_t* label_space = lv_label_create(distance_cont);
	lv_label_set_text(label_space, " ");
	lv_obj_set_style_text_font(label_space, &lv_font_montserrat_14, 0);
	lv_obj_set_style_text_color(label_space, lv_color_hex(0xFFFFFF), 0);
	
	dynamic_data.remDistance = lv_label_create(distance_cont);
	lv_obj_add_style(dynamic_data.remDistance, &style.val_14_w, 0);
	lv_label_set_text(dynamic_data.remDistance, "00.0");

	lv_obj_t* label_distance_km = lv_label_create(distance_cont);
	lv_obj_add_style(label_distance_km, &style.val_10_w, 0);
	lv_label_set_text(label_distance_km, "km");


	/*------爬升-------------*/
	lv_obj_t* ascend_cont = lv_obj_create(core_top_cont);

	//移除所有样式
	apply_ghost_config(ascend_cont);
	//设置容器大小
	lv_obj_set_size(ascend_cont, 68, 17);

	//设置水平布局
	lv_obj_set_flex_flow(ascend_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(ascend_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);

	ui_layout.ui_ascend = show_icon(ascend_cont, ResourcePool::GetImage("ascend"), lv_color_hex(0xFFFFFF));

	//设置字体样式
	dynamic_data.remAscend = lv_label_create(ascend_cont);
	lv_obj_add_style(dynamic_data.remAscend, &style.val_14_w, 0);
	lv_label_set_text(dynamic_data.remAscend, "0000");

	lv_obj_t* label_ascend_m = lv_label_create(ascend_cont);
	lv_obj_add_style(label_ascend_m, &style.val_10_w, 0);
	lv_label_set_text(label_ascend_m, "m ");


	/*------下降-------------*/
	lv_obj_t* descend_cont = lv_obj_create(core_top_cont);

	//移除所有样式
	apply_ghost_config(descend_cont);
	//设置容器大小
	lv_obj_set_size(descend_cont, 68, 17);

	//设置水平布局
	lv_obj_set_flex_flow(descend_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(descend_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);

	ui_layout.ui_descend = show_icon(descend_cont, ResourcePool::GetImage("descend"), lv_color_hex(0xFFFFFF));

	dynamic_data.remDescend = lv_label_create(descend_cont);
	lv_obj_add_style(dynamic_data.remDescend, &style.val_14_w, 0);
	lv_label_set_text(dynamic_data.remDescend, "0000");

	lv_obj_t* label_descend_m = lv_label_create(descend_cont);
	lv_obj_add_style(label_descend_m, &style.val_10_w, 0);
	lv_label_set_text(label_descend_m, "m ");



	/*-----全程进度条------*/
	lv_obj_t* core_mid_cont = lv_obj_create(core_data_cont);

	//移除所有样式
	apply_ghost_config(core_mid_cont);
	//设置容器大小.
	lv_obj_set_size(core_mid_cont, 200, 12);

	// 水平，不换行，首尾贴边，中间等距
	lv_obj_set_flex_flow(core_mid_cont, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(core_mid_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
	//添加左侧占位
	lv_obj_set_style_pad_left(core_mid_cont, 12, 0);

	/*---添加进度条文件----*/
	lv_obj_t* prog_cont = lv_obj_create(core_mid_cont);
	apply_ghost_config(prog_cont);
	lv_obj_set_size(prog_cont, RACE_LENTH, 12);
	// 设置流向为水平+竖直排列
	lv_obj_set_flex_flow(prog_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(prog_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_SPACE_EVENLY);
	//初始化进度条
	InitIndicator(prog_cont);


	/*---添加字体文件----*/
	lv_obj_t* prog_label_cont = lv_obj_create(core_mid_cont);
	apply_ghost_config(prog_label_cont);
	lv_obj_set_size(prog_label_cont, 36, 12);
	// 设置流向为水平+竖直排列
	lv_obj_set_flex_flow(prog_label_cont, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(prog_label_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
	//初始化进度条
	dynamic_data.curProg_percent = lv_label_create(prog_label_cont);

	lv_obj_add_style(dynamic_data.curProg_percent, &style.val_12, 0);
	lv_obj_set_style_text_color(dynamic_data.curProg_percent, lv_color_hex(0x00BB5F), 0);;
	lv_label_set_text(dynamic_data.curProg_percent, "100%");



	/*----------------运动时间初始化数据------------------------*/
	lv_obj_t* motion_dur_cont = lv_obj_create(top_cont);

	//移除所有样式
	apply_ghost_config(motion_dur_cont);
	lv_obj_set_size(motion_dur_cont, 70, 48);

	// 设置流向为列 (Column)，即垂直排列
	lv_obj_set_flex_flow(motion_dur_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(motion_dur_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	dynamic_data.motion_dur = lv_label_create(motion_dur_cont);
	lv_obj_add_style(dynamic_data.motion_dur, &style.val_12, 0);
	lv_label_set_text(dynamic_data.motion_dur, "3h20m");

	ui_layout.label_motion_dur = lv_label_create(motion_dur_cont);
	lv_obj_add_style(ui_layout.label_motion_dur, &style.val_10, 0);
	lv_label_set_text(ui_layout.label_motion_dur, "RACE-T");



	/*----------------底部容器布局------------------------*/
	lv_obj_t* bottom_cont = lv_obj_create(layout.top_layout);

	//移除所有样式
	apply_ghost_config(bottom_cont,false);
	/* 2. 设置容器固定大小 */
	lv_obj_set_size(bottom_cont, MID_LAYOUT_W, 32); // 故意设小一点，方便观察内容超出
	lv_obj_center(bottom_cont);
	/*设置容器布局方式*/
	lv_obj_set_flex_flow(bottom_cont, LV_FLEX_FLOW_ROW_WRAP);
	lv_obj_set_flex_align(bottom_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER);

	/*----------------左侧等强配速------------------------*/
	lv_obj_t* pace_cont = lv_obj_create(bottom_cont);

	//移除所有样式
	apply_ghost_config(pace_cont);
	lv_obj_set_size(pace_cont, 48, 36);
	//设置排列方式
	lv_obj_set_flex_flow(pace_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(pace_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER);

	ui_layout.ui_eq_pace = show_icon(pace_cont, ResourcePool::GetImage("eq_pace"), lv_color_hex(0xFFFFFF));
	dynamic_data.eq_pace = lv_label_create(pace_cont);
	lv_obj_add_style(dynamic_data.eq_pace, &style.val_12, 0);
	lv_obj_set_style_text_color(dynamic_data.eq_pace, lv_color_hex(0xFFFFFF),0);
	lv_label_set_text(dynamic_data.eq_pace, "9'46''");


	/*----------------CP点标记------------------------*/
	lv_obj_t* cp_cont = lv_obj_create(bottom_cont);

	//移除所有样式
	apply_ghost_config(cp_cont);
	lv_obj_set_size(cp_cont, 200, 25);

	init_data.CP_index = lv_label_create(cp_cont);
	lv_obj_add_style(init_data.CP_index, &style.val_12, 0);
	lv_obj_set_style_text_color(init_data.CP_index, lv_color_hex(0x00BB5F), 0);
	lv_label_set_text(init_data.CP_index, "CP0");

	//对齐左侧
	lv_obj_align(init_data.CP_index, LV_ALIGN_TOP_LEFT, 0, 0);



	/*----------------关门时间标记------------------------*/
	lv_obj_t* ddl_time = lv_obj_create(bottom_cont);

	//移除所有样式
	apply_ghost_config(ddl_time);
	lv_obj_set_size(ddl_time, 70, 36);
	//设置排列方式
	lv_obj_set_flex_flow(ddl_time, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(ddl_time, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER);

	ui_layout.label_ddl_time = lv_label_create(ddl_time);
	lv_obj_add_style(ui_layout.label_ddl_time, &style.val_10, 0);
	lv_label_set_text(ui_layout.label_ddl_time, "CUT-OFF");

	init_data.ddl_time = lv_label_create(ddl_time);
	lv_obj_add_style(init_data.ddl_time, &style.val_10, 0);
	lv_label_set_text(init_data.ddl_time, "10:30");
}
//初始化中间内容
void InRaceView::InitMID(lv_obj_t* root) {

	/*----------------顶端容器初始化数据------------------------*/
	lv_obj_t* top_cont = lv_obj_create(layout.mid_layout);
	/* 初始化样式 */
	apply_ghost_config(top_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(top_cont, MID_LAYOUT_W, 24); 

	/*-----补给UI容器初始化----*/
	dynamic_data.aid_supply_layout = lv_obj_create(top_cont);
	/* 初始化样式 */
	apply_ghost_config(dynamic_data.aid_supply_layout, false);
	//设置布局
	lv_obj_set_flex_flow(dynamic_data.aid_supply_layout, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(dynamic_data.aid_supply_layout, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	/* 设置容器固定大小 */
	lv_obj_set_size(dynamic_data.aid_supply_layout, 45, 24);
	// 给父容器左右留白
	lv_obj_set_style_pad_left(top_cont, 5, 0);
	lv_obj_set_style_pad_right(top_cont, 10, 0);
	dynamic_data.aid_supply = show_icon(dynamic_data.aid_supply_layout, ResourcePool::GetImage("aid_supplies"), lv_color_hex(0xFFFFFF));
	
	//调整UI布局
	lv_obj_align(dynamic_data.aid_supply_layout, LV_ALIGN_CENTER, 0, 0);



	/*-----中间容器初始化----*/
	lv_obj_t* mid_cont = lv_obj_create(layout.mid_layout);
	/* 初始化样式 */
	apply_ghost_config(mid_cont, false);
	//设置布局、等间距布局
	lv_obj_set_flex_flow(mid_cont, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(mid_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_SPACE_EVENLY);
	/* 设置容器固定大小 */
	lv_obj_set_size(mid_cont, MID_LAYOUT_W, ALT_BOX_H);
	// 给父容器左留白
	lv_obj_set_style_pad_left(mid_cont, MID_LEFT_GAP, 0);


	/*----绘制海拔轴测图----*/
	//box容器
	lv_obj_t* alt_box_cont = lv_obj_create(mid_cont);
	/* 初始化样式 */
	apply_ghost_config(alt_box_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(alt_box_cont, ALT_BOX_W, ALT_BOX_H);


	//创建海拔轴测图
	lv_obj_t* alt_cont = lv_obj_create(alt_box_cont);
	/* 初始化样式 */
	apply_ghost_config(alt_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(alt_cont, ALT_LAYOUT_W, ALT_LAYOUT_H); 
	lv_obj_align(alt_cont, LV_ALIGN_CENTER, 0, 0);	//设置定位
	//绘制五根分割线
	create_separator_lines(alt_cont);
	build_altitude_ui(alt_cont);

	//绘制当前位置
	dynamic_data.pos_pin = create_pin_marker(alt_box_cont, 8, 3, ALT_BOX_H, 0, 0, false);
	lv_obj_align_to(dynamic_data.pos_pin,alt_cont, LV_ALIGN_TOP_LEFT, 0, 0);	//设置定位

	//绘制补给点
	dynamic_data.aid_pin = create_pin_marker(alt_box_cont, 8, 3, ALT_BOX_H, 150, 0, true);
	lv_obj_align_to(dynamic_data.aid_pin, alt_cont, LV_ALIGN_BOTTOM_MID, 0, 0);	//设置定位



	/*----绘制海拔刻度----*/
	lv_obj_t* alt_sacle_cont = lv_obj_create(mid_cont);
	/* 初始化样式 */
	apply_ghost_config(alt_sacle_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(alt_sacle_cont, MID_RIGHT_GAP, ALT_BOX_H); 
	//设置布局
	lv_obj_set_flex_flow(alt_sacle_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(alt_sacle_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	//海拔刻度数据
	init_data.alt_max = lv_label_create(alt_sacle_cont);
	lv_obj_add_style(init_data.alt_max, &style.val_8, 0); // 专用 8 号小字
	lv_obj_set_style_text_color(init_data.alt_max, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(init_data.alt_max, "0000");

	init_data.alt_xd = lv_label_create(alt_sacle_cont);
	lv_obj_add_style(init_data.alt_xd, &style.val_8, 0); // 专用 8 号小字
	lv_obj_set_style_text_color(init_data.alt_xd, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(init_data.alt_xd, "0000");

	init_data.alt_mid = lv_label_create(alt_sacle_cont);
	lv_obj_add_style(init_data.alt_mid, &style.val_8, 0); // 专用 8 号小字
	lv_obj_set_style_text_color(init_data.alt_mid, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(init_data.alt_mid, "0000");

	init_data.alt_dm = lv_label_create(alt_sacle_cont);
	lv_obj_add_style(init_data.alt_dm, &style.val_8, 0); // 专用 8 号小字
	lv_obj_set_style_text_color(init_data.alt_dm, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(init_data.alt_dm, "0000");

	init_data.alt_min = lv_label_create(alt_sacle_cont);
	lv_obj_add_style(init_data.alt_min, &style.val_8, 0); // 专用 8 号小字
	lv_obj_set_style_text_color(init_data.alt_min, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(init_data.alt_min, "0000");



	/*-----底部-当前路程初始化----*/
	lv_obj_t* bottom_cont = lv_obj_create(layout.mid_layout);
	/* 初始化样式 */
	apply_ghost_config(bottom_cont, false);
	/* 设置容器固定大小 */
	lv_obj_set_size(bottom_cont, MID_LAYOUT_W, 16);
	// 给父容器设置左右各 10 像素的留白
	lv_obj_set_style_pad_left(bottom_cont, 5, 0);
	lv_obj_set_style_pad_right(bottom_cont, 10, 0);

	/*-----当前位置/路程初始化----*/
	lv_obj_t* cur_pos_cont = lv_obj_create(bottom_cont);
	/* 初始化样式 */
	apply_ghost_config(cur_pos_cont, false);
	lv_obj_set_size(cur_pos_cont, 45, 16);
	lv_obj_align(cur_pos_cont, LV_ALIGN_LEFT_MID, 0, 0);

	//设置布局
	lv_obj_set_flex_flow(cur_pos_cont, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(cur_pos_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_CENTER);



	// 当前位移
	dynamic_data.pos_distance = lv_label_create(cur_pos_cont);
	lv_obj_add_style(dynamic_data.pos_distance, &style.val_14, 0);
	lv_label_set_text(dynamic_data.pos_distance, "11.5");

	// 单位km
	lv_obj_t* cur_pos_km = lv_label_create(cur_pos_cont);
	lv_obj_add_style(cur_pos_km, &style.val_10, 0); // 专用 10 号小字
	lv_label_set_text(cur_pos_km, " Km");


}

void InRaceView::InitBOTTOM(lv_obj_t* root) {

	/*------------左侧起始位置的容器--------------------*/
	lv_obj_t* pos_start_cont = lv_obj_create(layout.bottom_layout);
	//移除所有样式
	apply_ghost_config(pos_start_cont);
	//设置容器大小
	lv_obj_set_size(pos_start_cont, 50, BOTTOM_LAYOUT_H);

	//设置字体样式
	lv_obj_t* pos_start = lv_label_create(pos_start_cont);
	lv_obj_add_style(pos_start, &style.val_12, 0);
	lv_label_set_text(pos_start, "0");



	/*------------中间时间的储存容器--------------------*/

	lv_obj_t* time_cont = lv_obj_create(layout.bottom_layout);
	//移除所有样式
	apply_ghost_config(time_cont);
	//设置容器大小
	lv_obj_set_size(time_cont, 150, BOTTOM_LAYOUT_H);
	//设置布局
	lv_obj_set_flex_flow(time_cont, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(time_cont, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_SPACE_EVENLY);


	/*-----计划用时------*/
	lv_obj_t* pla_time_cont = lv_obj_create(time_cont);

	//移除所有样式
	apply_ghost_config(pla_time_cont);
	//设置大小
	lv_obj_set_size(pla_time_cont, 60, 48);

	// 设置流向为列 (Column)，即垂直排列
	lv_obj_set_flex_flow(pla_time_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(pla_time_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	// 计划时间
	init_data.label_plan_time = lv_label_create(pla_time_cont);
	lv_obj_add_style(init_data.label_plan_time, &style.val_20, 0); // 专用 10 号小字
	lv_obj_set_style_text_color(init_data.label_plan_time, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(init_data.label_plan_time, "24:59");

	// 计划时间文本
	ui_layout.label_plan_time = lv_label_create(pla_time_cont);
	lv_obj_add_style(ui_layout.label_plan_time, &style.val_12, 0); // 专用 12 号大字
	lv_obj_set_style_text_color(ui_layout.label_plan_time, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(ui_layout.label_plan_time, "PLA-T");



	/*-----实际用时------*/
	lv_obj_t* act_time_cont = lv_obj_create(time_cont);

	//移除所有样式
	apply_ghost_config(act_time_cont);
	//设置大小
	lv_obj_set_size(act_time_cont, 60, 48);

	// 设置流向为列 (Column)，即垂直排列
	lv_obj_set_flex_flow(act_time_cont, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(act_time_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	// 计划时间
	dynamic_data.label_act_time = lv_label_create(act_time_cont);
	lv_obj_add_style(dynamic_data.label_act_time, &style.val_20, 0); // 专用 10 号小字
	lv_obj_set_style_text_color(dynamic_data.label_act_time, lv_color_hex(0x00BB5F), 0);
	lv_label_set_text(dynamic_data.label_act_time, "24:59");

	// 计划时间文本
	ui_layout.label_act_time = lv_label_create(act_time_cont);
	lv_obj_add_style(ui_layout.label_act_time, &style.val_12, 0); // 专用 12 号大字
	lv_obj_set_style_text_color(ui_layout.label_act_time, lv_color_hex(0xFFFFFF), 0);
	lv_label_set_text(ui_layout.label_act_time, "EST-T");

	
	


	/*------------右侧最终位置的容器--------------------*/
	lv_obj_t* pos_end_cont = lv_obj_create(layout.bottom_layout);
	//移除所有样式
	apply_ghost_config(pos_end_cont);
	//设置容器大小
	lv_obj_set_size(pos_end_cont, 50, BOTTOM_LAYOUT_H);

	//设置字体样式
	init_data.distance = lv_label_create(pos_end_cont);
	lv_obj_add_style(init_data.distance, &style.val_12, 0);
	lv_label_set_text(init_data.distance, "27.4");
	lv_obj_align(init_data.distance,LV_ALIGN_TOP_MID,-5,0);

	//设置字体
	lv_obj_t* distance_km = lv_label_create(pos_end_cont);
	lv_obj_add_style(distance_km, &style.val_10, 0);
	lv_label_set_text(distance_km, "km");
	lv_obj_align_to(distance_km, init_data.distance,LV_ALIGN_OUT_RIGHT_BOTTOM, 0, -1);

}

void InRaceView::InitChart(lv_obj_t* root) {
	
	

}

void InRaceView::Init(lv_obj_t* root) {
	//初始化样式、布局
	InitStyle(root);
	InitLayout(root);

	//初始化布局
	InitTOP(root);
	InitMID(root);
	InitBOTTOM(root);
}

#ifndef _PLATFORM_H_
#define _PLATFORM_H_

#include"util.h"
#include"camera.h"

extern bool is_debug;

class Platform
{
public:
	//平台碰撞外形
	struct Collisionshape
	{
		float y;            //竖直位置
		float left, right;  //左右边缘坐标
	};
public:
	//检测是否碰撞
	Collisionshape shape;
	//用于渲染绘图
	IMAGE* img = nullptr;
	POINT render_position = { 0 };


public:
	Platform() = default;
	~Platform() = default;

	void on_draw(const Camera& camera)const
	{
		putimage_alpha(camera, render_position.x, render_position.y, img);
		if (is_debug)
		{
			setlinecolor(RGB(255, 0, 0));
			line(camera, (int)shape.left, (int)shape.y, (int)shape.right, (int)shape.y);
		}
	}
};



#endif  //_PLATFORM_H_
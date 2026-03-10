#ifndef _BULLET_
#define _BULLET_

#include"vector2.h"
#include"player_id.h"
#include"camera.h"

#include <functional>
#include <graphics.h>

extern bool is_debug;

class Bullet
{
public:
	Bullet() = default;
	~Bullet() = default;

	void set_damage(int value)
	{
		damage = value;
	}

	int get_damage()const
	{
		return damage;
	}

	void set_position(float x,float y)
	{
		position.x = x, position.y = y;
	}

	const Vector2& get_position()const
	{
		return position;
	}

	const Vector2& get_size()const
	{
		return size;
	}

	void set_velocity(float x, float y)
	{
		velocity.x = x, velocity.y = y;
	}

	void set_collide_target(PlayerID target)
	{
		target_id = target;
	}

	PlayerID get_collide_target()const
	{
		return target_id;
	}

	void set_callback(std::function<void()> callback)
	{
		this->callback = callback;
	}

	void set_valid(bool flag)
	{
		valid = flag;
	}

	bool get_valid()const
	{
		return valid;
	}

	bool check_can_remove()const
	{
		return can_remove;
	}

	virtual void on_collide()
	{
		if (callback)
			callback();
	}

	//检测碰撞,传入的参数是玩家的位置和尺寸，检测子弹中心是否进入玩家的矩形范围
	virtual bool check_collide(const Vector2& position, const Vector2& size)
	{
		return this->position.x + this->size.x / 2 >= position.x
			&& this->position.x + this->size.x / 2 <= position.x + size.x
			&& this->position.y + this->size.y / 2 >= position.y
			&& this->position.y + this->size.y / 2 <= position.y + size.y;
	}

	virtual void on_update(int delta)
	{
		position += velocity * (float)delta;
	}

	virtual void on_draw(const Camera& camera)const
	{ 
		if (is_debug)
		{
			setfillcolor(RGB(255, 255, 255));
			setlinecolor(RGB(255, 255, 255));
			rectangle((int)position.x, (int)position.y,
				(int)(position.x + size.x), (int)(position.y + size.y));
			solidcircle((int)(position.x + size.x / 2), (int)(position.y + size.y / 2), 5);

		}
	}

protected:
	Vector2 position;  //子弹位置
	Vector2 velocity;  //子弹速度
	Vector2 size;      //子弹尺寸
	int damage = 10;    //子弹伤害
	bool valid = true;  //子弹是否有效
	bool can_remove = false;  //子弹是否可以移除
	std::function<void()> callback;  //子弹碰撞的回调函数
	PlayerID target_id = PlayerID::P1;  //子弹碰撞目标玩家

protected:
	//检测子弹是否超出屏幕,如果超出屏幕则设置为可以移除
	bool check_if_exceed_screen()
	{
		return (position.x + size.x <= 0|| position.x >= getwidth()
			|| position.y + size.y <= 0 || position.y >= getheight());
	}
};



#endif // !_BULLET_


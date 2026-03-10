#ifndef _PEA_BULLET_
#define _PEA_BULLET_

#include "bullet.h"
#include"animation.h"
#include<iostream>

extern IMAGE img_pea;
extern Atlas atlas_pea_break;

class PeaBullet : public Bullet
{
public:

	PeaBullet()
	{
		size.x = 64;
		size.y = 64;
		damage = 10;

		animation_break.set_atlas(&atlas_pea_break);
		animation_break.set_interval(100);
		animation_break.set_loop(false);
		animation_break.set_callback(
			[&]()
		{ can_remove = true; }
		);
	}
	~PeaBullet() = default;
	void on_collide() 
	{
		//重写且还要调用基类的on_collide
		Bullet::on_collide();

		switch (rand() % 3)
		{
		case 0:
			mciSendString(_T("play pea_break_1 from 0"), NULL, 0, NULL);
			break;
		case 1:
			mciSendString(_T("play pea_break_2 from 0"), NULL, 0, NULL);
			break;		  
		case 2:			  
			mciSendString(_T("play pea_break_3 from 0"), NULL, 0, NULL);
			break;		  
		default:
			break;
		}

	}
	bool check_collide(const Vector2& position, const Vector2& size) 
	{
		return this->position.x + this->size.x / 2 >= position.x
			&& this->position.x + this->size.x / 2 <= position.x + size.x
			&& this->position.y + this->size.y / 2 >= position.y
			&& this->position.y + this->size.y / 2 <= position.y + size.y;
	}
	void on_update(int delta)
	{
		
		position += velocity * (float)delta;

		if (!valid)
		{
			animation_break.on_update(delta);
		}

		if (check_if_exceed_screen())
			can_remove = true;
	}
	void on_draw(const Camera& camera)const
	{
		if (valid)
		{
			putimage_alpha(camera, (int)position.x, (int)position.y, &img_pea);
		}
		else
		{
			animation_break.on_draw(camera, (int)position.x, (int)position.y);
		}
		Bullet::on_draw(camera);
	}
private:
	Animation animation_break; //豌豆子弹破碎动画
};


#endif // !_PEA_BULLET_


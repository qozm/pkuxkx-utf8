// wulei.c 五雷咒（自定义作弊版）
// 不依赖任何武学：不看技能/经验/等级，不消耗内力精力，自身不 busy，
// 空手或持兵器都能用。连续五道雷，每道 200 点气血 + 200 点精神伤害，
// 并且每一道都让对手 busy 1 秒。
// 用法：perform wulei [目标]  或  wulei [目标]
#include <ansi.h>

inherit F_CLEAN_UP;

#define WULEI_HITS   5
#define WULEI_DAMAGE 200
// 固定 95% 命中，不看双方等级、身法、躲闪
#define WULEI_HIT_RATE 95

void strike(object me, object target, int n);

int main(object me, string arg)
{
	object target;
	object *enemies;
	int i;

	if (!objectp(me) || !living(me))
		return 0;
	if (environment(me) && environment(me)->query("no_fight"))
		return notify_fail("这里不准战斗。\n");

	if (stringp(arg) && arg != "")
		target = present(arg, environment(me));
	if (!objectp(target) || !living(target))
	{
		enemies = me->query_enemy();
		if (arrayp(enemies) && sizeof(enemies))
			for (i = 0; i < sizeof(enemies); i++)
				if (objectp(enemies[i]) && living(enemies[i]))
				{
					target = enemies[i];
					break;
				}
	}
	if (!objectp(target))
		return notify_fail("你眼前没有对手。\n");
	if (target == me)
		return notify_fail("你不能对自己使用五雷咒。\n");

	message_vision(HIC "$N口中念念有词，天空中隐隐传来阵阵雷声……\n" NOR, me);
	strike(me, target, 1);
	return 1;
}

void strike(object me, object target, int n)
{
	string *cn = ({"一", "二", "三", "四", "五"});

	if (!objectp(me) || !objectp(target))
		return;
	if (!living(target) || environment(me) != environment(target))
		return;

	// 固定 95% 命中：不比较双方等级/身法，只掷一次 0~99 的随机数
	if (random(100) < WULEI_HIT_RATE)
	{
		message_vision(HIM "$N的「五雷咒」第" + cn[n - 1] + "道雷光劈向$n！\n" NOR,
			me, target);
		target->receive_damage("qi", WULEI_DAMAGE, me);
		target->receive_damage("jing", WULEI_DAMAGE, me);
		target->start_busy(1);
		if (target->query("qi") < 0 && living(target))
			target->die();
	}
	else
	{
		message_vision(HIY "$N的「五雷咒」第" + cn[n - 1] + "道雷光被$n闪身躲过！\n" NOR,
			me, target);
		target->start_busy(1);
	}

	// 每道雷间隔 1 秒，保证每一道都是独立的 busy
	if (n < WULEI_HITS && living(target))
		call_out("strike", 1, me, target, n + 1);
}

int help(object me)
{
	write(@HELP
指令格式: perform wulei [目标]
           wulei [目标]

五雷咒（自定义版）：不依赖任何武学，不看技能、经验和等级，
不消耗内力与精力，自身不会 busy，空手或持兵器均可使用。
连续五道雷击，每道固定 95% 命中（不看目标等级），命中造成 200 点
气血和 200 点精神伤害，并让对手 busy 1 秒；不指定目标时自动选择
当前对手。
HELP
	);
	return 1;
}

state IDLE
{
	legs
	{
		idle : default
	}

	behavior Idle

	states
	{
		START_DEATH	: HEALTH "1030"
		READY	: PART_STATE "body" "READY_CLAW"
	}
}

state READY
{
	legs
	{
		ready : default
	}

	behavior Idle

	states
	{
		START_DEATH	: HEALTH "1030"
		IDLE		: PART_STATE "body" "FIGHT"
		ATTACK	: PART_STATE "body" "ATTACK_CLAW"
	}
}

state ATTACK
{
	legs
	{
		attack : default
	}

	behavior Idle

	states
	{
		START_DEATH	: HEALTH "1030"
		IDLE		: ANIM_DONE
	}
}

state START_DEATH
{
	legs
	{
		death : default
	}

	entrycommands
	{
		health 25
		attachmodel fx_bspurt4.tik bone_t01_02 2
		attachmodel fx_bspurt5.tik bone_t01_03 2
		attachmodel fx_bspurt4.tik bone_t01_04 2
		attachmodel fx_bspurt5.tik tag_claw 2
	}

	behavior Idle
}

state DEATH
{
	legs
	{
		death : default
	}

	entrycommands
	{
		removeattachedmodel bone_t01_02
		removeattachedmodel bone_t01_03
		removeattachedmodel bone_t01_04
		removeattachedmodel tag_claw
		surface all +nodraw
		spawnbloodygibs 5 3
		notsolid
	}	
}

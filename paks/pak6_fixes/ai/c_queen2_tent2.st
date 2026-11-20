state IDLE
{
	legs
	{
		idle : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		READY_CENTIPEDE	: PART_STATE "body" "READY_CENTIPEDE"
		READY_JABBERWOCK	: PART_STATE "body" "READY_JABBERWOCK"
		READY_HATTER	: PART_STATE "body" "READY_HATTER"
	}
}

state READY_CENTIPEDE
{
	legs
	{
		grow_centipede : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		IDLE			: PART_STATE "body" "FIGHT"
		GROW_CENTIPEDE	: ANIM_DONE
	}
}

state GROW_CENTIPEDE
{
	legs
	{
		ready_centipede : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		ATTACK_CENTIPEDE	: ANIM_DONE
	}
}

state ATTACK_CENTIPEDE
{
	legs
	{
		attack_centipede : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		RETURN_CENTIPEDE	: ANIM_DONE
	}
}

state RETURN_CENTIPEDE
{
	legs
	{
		return_centipede : default
	}

	behavior Idle

	states
	{
		START_DEATH	: HEALTH "1030"
		IDLE		: ANIM_DONE
	}
}

state READY_JABBERWOCK
{
	legs
	{
		grow_jabberwock : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		IDLE			: PART_STATE "body" "FIGHT"
		GROW_JABBERWOCK	: ANIM_DONE
	}
}

state GROW_JABBERWOCK
{
	legs
	{
		ready_jabberwock : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		ATTACK_JABBERWOCK	: ANIM_DONE CHANCE "0.5"
		ATTACK_JABBEREYE	: ANIM_DONE
	}
}

state ATTACK_JABBERWOCK
{
	legs
	{
		attack_jabberwock_spit : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		RETURN_JABBERWOCK	: ANIM_DONE
	}
}

state ATTACK_JABBEREYE
{
	legs
	{
		attack_jabberwock_eye : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		RETURN_JABBERWOCK	: ANIM_DONE STATE_TIME "2"
	}
}

state RETURN_JABBERWOCK
{
	legs
	{
		return_jabberwock : default
	}

	behavior Idle

	states
	{
		START_DEATH	: HEALTH "1030"
		IDLE		: ANIM_DONE
	}
}

state READY_HATTER
{
	legs
	{
		grow_hatter : default
	}

	behavior Idle

	states
	{
		START_DEATH	: HEALTH "1030"
		IDLE		: PART_STATE "body" "FIGHT"
		GROW_HATTER	: ANIM_DONE
	}
}

state GROW_HATTER
{
	legs
	{
		ready_hatter : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		ATTACK_HATTER	: ANIM_DONE
	}
}

state ATTACK_HATTER
{
	legs
	{
		attack_hatter : default
	}

	behavior Idle

	states
	{
		START_DEATH		: HEALTH "1030"
		RETURN_HATTER	: ANIM_DONE
	}
}

state RETURN_HATTER
{
	legs
	{
		return_hatter : default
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
		attachmodel fx_bspurt4.tik bone_t02_02 2
		attachmodel fx_bspurt5.tik bone_t02_03 2
		attachmodel fx_bspurt4.tik b_t02_04 2
		attachmodel fx_bspurt5.tik tag_jab_mouth 2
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
		removeattachedmodel bone_t02_02
		removeattachedmodel bone_t02_03
		removeattachedmodel b_t02_04
		removeattachedmodel tag_jab_mouth
		surface all +nodraw
		spawnbloodygibs 5 3
		notsolid
	}	
}

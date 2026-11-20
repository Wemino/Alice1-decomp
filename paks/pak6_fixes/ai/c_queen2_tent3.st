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
		attachmodel fx_bspurt4.tik bone_t03_02 2
		attachmodel fx_bspurt5.tik bone_t03_03 2
		attachmodel fx_bspurt4.tik bone_t03_04 2
		attachmodel fx_bspurt5.tik tag_tip 2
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
		removeattachedmodel bone_t03_02
		removeattachedmodel bone_t03_03
		removeattachedmodel bone_t03_04
		removeattachedmodel tag_tip
		surface all +nodraw
		spawnbloodygibs 5 3
		notsolid
	}	
}

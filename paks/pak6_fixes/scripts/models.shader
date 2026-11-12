// pete - made for the lantern model (transparent glass)
// fixme make it an additive shader so it sorts with water right
models/lantern/glass
{
	surfaceparm trans
	surfaceparm nolightmap
	qer_editorimage	models/lantern/glass2.tga
	cull none
	{
		map models/lantern/glass2.tga
//		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		blendfunc GL_ONE GL_ONE
		rgbGen identity
	}
}

models/lantern/strut
{
	cull none
	surfaceparm nolightmap
	qer_editorimage	models/lantern/strut.tga
	{
		map models/lantern/strut.tga
		rgbGen identity
	}
}

models/lantern/sides
{
	cull none
	surfaceparm nolightmap
	qer_editorimage	models/lantern/sides.tga
	{
		map models/lantern/sides.tga
		rgbGen identity
	}
}

models/lantern/toppoint
{
	cull none
	surfaceparm nolightmap
	qer_editorimage	models/lantern/toppoint.tga
	{
		map models/lantern/toppoint.tga
		rgbGen identity
	}
}

models/lantern/botpoint
{
	cull none
	surfaceparm nolightmap
	qer_editorimage	models/lantern/botpoint.tga
	{
		map models/lantern/botpoint.tga
		rgbGen identity
	}
}

// the fire imp's pitchfork
models/fork/fork
{
	surfaceparm nolightmap
	{
		map models/fork/fork6.tga
		rgbGen identity
	}
	{
		map models/fork/forkeffect7.tga
//		map textures/liquid/Q3lavahell.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
//		tcMod scroll 0 0.25
		tcMod scroll 0.5 0.25
//		tcMod scroll 2 1
//		tcMod stretch 1 0.1 0 5
//		tcMod turb 0 0.02 0 2
//		rgbGen identity
	}
}

// pete -- the metal backplate for torch2.tik, needs a fake specular lightmap
models/torch2/torcbase
{
	tessSize 64
	surfaceparm nolightmap
	qer_editorimage	models/torch2/torcbase.tga
	{
		map models/torch2/torcbase.tga
		rgbGen identity
	}
	{
		map textures/metals/envmap_gold.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcGen environment
	}
}

// pete -- the metal holder for torch2.tik, needs a fake specular lightmap
models/torch2/holder
{
	tessSize 64
	surfaceparm nolightmap
	qer_editorimage	models/torch2/holder.tga
	{
		map models/torch2/holder.tga
		rgbGen identity
	}
	{
		map textures/metals/envmap_gold.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcGen environment
	}
}

// pete -- the metal holder for torch2.tik, needs a fake specular lightmap
models/torch2/holder2
{
	tessSize 64
	surfaceparm nolightmap
	qer_editorimage	models/torch2/holder2.tga
	{
		map models/torch2/holder2.tga
		rgbGen identity
	}
	{
		map textures/metals/envmap_gold.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcGen environment
	}
}

// pete - this is the skin for the rope beam
ropebeam
{
	tessSize 64
	surfaceparm nolightmap
	{
		map gfx/2d/rope.tga
		rgbGen identity
	}
}

// pete - this is the skin for the rope end caps
ropecap
{
	tessSize 64
	surfaceparm nolightmap
	{
		map gfx/2d/ropecap.tga
		rgbGen identity
	}
}

// filthy mcnasty - skin for the maple leaf ambient model
models/giant/leaf_ds
{
	cull none
	{
		map models/giant/leaf_ds/skin02.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen lightingdiffuse
	}
}

models/frogfootman/skin01
{

	cull disable
	{
		map models/frogfootman/skin01.tga
		rgbGen lightingdiffuse
	}
}

models/frogfootman/skin02
{

	cull disable
	{
		map models/frogfootman/skin02.tga
		rgbGen lightingdiffuse
	}
}

// Aaron - Booj skin model test trickies!
models/characters/boojum/skin01
{

	cull disable
	{
		map models/characters/boojum/skinfront.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		// blendFunc blend
		depthWrite		
		rgbGen lightingdiffuse
	}	
	{
		map models/characters/boojum/skin01_g.tga
		blendfunc add		
	}
}

models/cloudtest/cskin
{

	cull disable
	{
		clampmap models/cloudtest/cskin.tga
		//depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0	
		alphagen dot 0 1
	}
}

xmodels/characters/cheshire/skin01
{

	cull disable
	{
		depthwrite
		map models/characters/cheshire/skin01.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha	
		alphaFunc GE128
		rgbgen lightingdiffuse		
	}
	{
		map models/characters/cheshire/skin01g.tga
		blendfunc gl_one gl_one
		rgbGen wave sin 1.2 .8 0 .2
	}
}

xmodels/characters/cheshire/skin02
{

	cull disable
	{
		depthwrite
		map models/characters/cheshire/skin02.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		alphaFunc GE128
		rgbgen lightingdiffuse
	}
	{
		map models/characters/cheshire/skin02g.tga
		blendfunc gl_one gl_one
		rgbgen wave sin .5 1 0 .05
	}
}

xmodels/characters/cheshire/skin03
{
	{
		map textures/testliq/ref7.tga		
		tcmod turb 0 1 0 .03		
	}
	{
		map models/characters/cheshire/skin03.tga
		blendfunc gl_dst_color gl_src_color
		rgbgen lightingdiffuse
	}
}

models/giant/shroom08/skin01
{

	cull disable
	{
		map models/giant/shroom08/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse
	}
}

models/giant/grasswall_skin
{
	

	cull disable
	{
		map models/giant/grasswall_skin.tga
		rgbGen lightingdiffuse		
	}
}

models/weapons/icewand/skin02
{

	cull disable
	{
		map models/weapons/icewand/skin02g.tga
		tcmod turb .5 1 0 .01
		tcmod scale .2 .2
		tcmod scroll .0 .10
		rgbGen wave sin 0.5 .1 0 0.5
	}
	{
		map models/weapons/icewand/skin02.tga
		//blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		blendfunc gl_src_alpha gl_one
		alphagen dot .5 .7
	}
}

models/weapons/icewand/skin01
{

	cull disable
	{
		map models/weapons/icewand/skin01.tga
	}

}

models/giant/leaf01/skin01
{

	cull disable
	{
		map models/giant/leaf01/skin01.tga
		//depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse
	}

}				

models/characters/bloodrose/skin01
{
	cull disable
	{
		map models/characters/bloodrose/skin01.tga
		rgbGen lightingdiffuse
	}
}

models/giant/grassleaf01/skin01
{

	cull disable
	{
		map models/giant/grassleaf01/skin01.tga	
		rgbGen lightingdiffuse
	}
}

models/giant/grassleaf06/skin01
{

	cull disable
	{
		map models/giant/grassleaf06/skin01.tga	
		rgbGen lightingdiffuse
	}
}

models/giant/grassleaf03/skin01
{

	cull disable
	{
		map models/giant/grassleaf03/skin01.tga
		rgbGen lightingdiffuse
	}
}

models/giant/grassleaf05/skin01
{

	cull disable
	{
		map models/giant/grassleaf05/skin01.tga	
		rgbGen lightingdiffuse
	}
}
			
models/characters/duchess/skin01
{

	cull disable
	{
		map models/characters/duchess/skin01.tga
		rgbGen lightingdiffuse
	}
}

models/characters/duchess/skin02
{

	cull disable
	{
		map models/characters/duchess/skin02.tga
		rgbGen lightingdiffuse
	}
}

models/lamp_wall01/skin01
{

	cull disable
	{
		map models/lamp_wall01/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse
	}
}

models/weapons/jacks/skin01
{
	{
		map models/weapons/jacks/skin01.tga
		tcGen environment
		rgbGen lightingdiffuse
	}
}

models/banner02/skin01
{
	cull disable
	{
		map models/banner02/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse
	}
}

models/torchere/skin01
{
	cull disable
	{
		map models/torchere/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse
	}
}	

// PGM -- the skin for the summoning vortex (demon dice)
models/fx_vortex
{
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	qer_editorimage	models/fx/fx_vortex/skin01.tga
	{
		map models/fx/fx_vortex/skin01.tga
		blendfunc GL_ONE GL_ONE
		rgbGen identity
	}
}

models/shield_demon_normal
{
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	qer_editorimage	models/fx/shield_demon_normal/skin01.tga
	{
		map models/fx/shield_demon_normal/skin01.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
		alphaGen entity
		//alphaFunc GT0
		//depthwrite
	}
	//{
	//	map models/fx/shield_demon_normal/skin01.tga
	//	blendfunc GL_ONE GL_ONE
	//	depthfunc equal
	//	tcMod scroll 5 5
	//}
}

models/fx_boojum_scream
{
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	deformVertexes wave 100 sin 3.000000 2.000000 0.100000 0.100000
	{
		map models/fx/fx_boojum_scream/skin01.tga
		blendfunc GL_ONE GL_ONE
		rgbGen identity
		tcMod turb 0 0.02 0 2
	}
}

// PGM - blue sparks from lightning impact
lightning_spark
{
	cull none
	{
		map models/fx/splinter/splinter1.tga
		blendFunc GL_ONE GL_ONE
		alphaGen entity
		rgbGen entity
	}
}
models/lamp_floor01/skin01
{
	cull disable		
	{
		map models/lamp_floor01/skin01.tga
	}
}
//red lamp
models/lamp_floor01/red_skin01
{
	cull disable		
	{
		map models/lamp_floor01/red_skin01.tga
	}
}
//blue lamp
models/lamp_floor01/blue_skin02
{
	cull disable		
	{
		map models/lamp_floor01/blue_skin02.tga
	}
}
models/healtharm/skin01
{
	cull disable
	{
		map models/healtharm/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse
	}
}
models/lamp_wall03/skin01
{
	cull disable
	{
		map models/lamp_wall03/skin01.tga		
	}
}

models/weapons/card_loose/cardface
{
	cull disable
	{
	map models/weapons/card_loose/cardface.tga
	rgbgen lightingdiffuse
	}
}

// DHM - Grasshoppertea Alice strap-ons
models/alice/grasshoppertea/wings/skin01
{
	cull disable
	{
	map models/alice/grasshoppertea/wings/skin01.tga
	blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	alphaGen constant 0.5
	rgbgen lightingdiffuse
	}
}

//Icewall effect
models/fx/icewall/skin01
{
	cull disable
	{
	map textures/effects/reflights.tga
	blendfunc gl_one gl_one
	tcgen environment
	}
	{
	map models/fx/icewall/skin01.tga
	blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	alphagen constant .3
	rgbgen lightingdiffuse
	}
}

models/obj/water_tornado/skin01
{

	cull disable
	{
		map models/obj/water_tornado/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/obj/water_tornado/skin02
{

	cull disable
	{
		map models/obj/water_tornado/skin02.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/fish_school/fish_schoola/skin01
{

	cull disable
	{
		map models/fish_school/fish_schoola/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/fish_school/fish_schoolb/skin01
{

	cull disable
	{
		map models/fish_school/fish_schoolb/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/fish_school/fish_schoolc/skin01
{

	cull disable
	{
		map models/fish_school/fish_schoolc/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/fx/teleporter01/skin01
{

	cull disable
	{
		map models/fx/teleporter01/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/fx/fx_explosion/skin01
{

	cull disable
	{
		map models/fx/fx_explosion/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/obj/bitterbook/skin01
{
	

	cull disable
	{
		map models/obj/bitterbook/skin01.tga
		rgbGen lightingdiffuse		
	}
}

models/ui/pieces/main/skin01
{
	

	cull disable
	{
		map models/ui/pieces/main/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse	
	}

}

models/ui/pieces/foldout/skin03
{
	

	cull disable
	{
		map models/ui/pieces/foldout/skin03.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GE128
		rgbGen lightingdiffuse	
	}

}

models/kelp/skin01
{

	cull disable
	{
		map models/kelp/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/kelp02/skin01
{

	cull disable
	{
		map models/kelp02/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}
models/kelp03/skin02
{

	cull disable
	{
		map models/kelp03/skin02.tga
		//depthWrite
		//blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		//alphaFunc GE128
		//alphatest greaterequal .3
		//rgbGen lightingdiffuse
	}
}

models/powerups/deadtime_watch/skin01
{

	cull disable
	{
		map models/powerups/deadtime_watch/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/fx/fx_deadtime/fx_deadtime
{

	cull disable
	{
		map models/fx/fx_deadtime/fx_deadtime.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		rgbGen lightingdiffuse
	}
}

models/characters/cheshire/skin01
{
	{
		map models/characters/cheshire/skin01.tga
		rgbGen lightingdiffuse
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphagen entity
		alphafunc gt0
		depthwrite
	}
}
models/characters/cheshire/skin02
{
	{
		map models/characters/cheshire/skin02.tga
		rgbGen lightingdiffuse
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphagen entity
		alphafunc ge128
		depthwrite
	}
	{
		map models/characters/cheshire/skin02g.tga		
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphagen entity
		depthfunc equal
		rgbgen wave sin .5 0.25 0 .5
	}
}
models/characters/cheshire/skin03
{
	{
		map models/characters/cheshire/skin03.tga
		rgbGen lightingdiffuse
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphagen entity
		alphafunc gt0
		depthwrite
	}
}

models/lantern3/skin01
{
	{
		map models/lantern3/glow.tga
	}
	{
		map models/lantern3/skin01.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
		rgbgen lightingdiffuse
	}
}
//black and white lantern for wchess1
models/lantern3/bw_skin01
{
	{
		map models/lantern3/glow.tga
	}
	{
		map models/lantern3/bw_skin01.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
		rgbgen lightingdiffuse
	}
}
models/giant/shroom01/g_shroom01
{
	{
		map models/giant/shroom01/g_shroom01.tga
		rgbgen lightingdiffuse
	}
	{
		map models/giant/shroom01/glow.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
		alphagen wave sin .5 .5 0 .3
		//rgbgen lightingdiffuse
	}
}
//chris door machine model
models/obj/door_machine01/skin01
{
	{
		map models/obj/door_machine01/skin01.tga
	        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen lightingdiffuse
		depthwrite
		alphatest greaterequal .3
	}
	
}
//chris Lanternfish
models/lantern_fish/skin01
{
	cull disable
	{
		map models/lantern_fish/skin01.tga
	        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen lightingdiffuse
		depthwrite
	}
	//{
		//map models/lantern_fish/skin01.tga
	//}
	//{
		//map models/lantern_fish/skin02.tga
		//blendfunc add
		
	//}
	
}


// JPW - for mana powerup
powerups/manashell
{
	deformvertexes move 0 0 1 sin 1 2 1 1
	cull disable
	{
		map textures/special/mana1.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
//		tcMod scale 5 5
		tcMod scroll 0.1 1
		alphagen dot 0.5 0
	}
}
// JPW - for mana powerup
powerups/manabase
{
	deformvertexes move 0 0 1 sin 1 2 1 1
	cull front
	{
		map models/pickups/m2/temp_grey.tga
		tcgen base

		rgbgen lightingdiffuse
	}
}

// JPW - for mana powerup
powerups/healthbase
{
	deformvertexes move 0 0 1 sin 1 2 1 1
	cull front
	{
		map models/pickups/h2/temp_grey.tga
		tcgen base

		rgbgen lightingdiffuse
	}
}

// JPW - for mana powerup
powerups/healthshell
{
	deformvertexes move 0 0 1 sin 1 2 1 1
	cull disable
	{
		map textures/special/health1.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
//		tcMod scale 5 5
		tcMod scroll 0.1 1
		alphagen dot 0.5 0
	}
}

// JPW
powerups/healthfluid
{	
	sort decal
	cull disable
	deformvertexes move 0 0 1 sin 1 2 1 1
	{
		map models/pickups/health_large/skin01.tga
		rgbGen wave sin 1 .4 0 .1
		tcMod scroll -0.2 -0.2
	}
	{
		map textures/liquid/grey1.tga
		blendfunc gl_one gl_one
		tcmod scale .5 1.5
		tcmod scroll .3 .3
	}
	{
		map textures/liquid/grey2.tga
		blendfunc gl_one gl_one
		tcmod scale .5 1.5
		tcmod scroll -.3 -.3
	}	
}

// JPW
powerups/manafluid
{	
	sort decal
	cull disable
	deformvertexes move 0 0 1 sin 1 2 1 1
	{
		map models/ui/pieces/main/skin_mana01.tga
		rgbGen wave sin 1 .3 0 .2
		tcMod scroll -0.16 -0.16
	}
	{
		map textures/liquid/grey1.tga
		blendfunc gl_one gl_one
		tcmod scale .5 1.5
		tcmod scroll .3 .3
	}
	{
		map textures/liquid/grey2.tga
		blendfunc gl_one gl_one
		tcmod scale .5 1.5
		tcmod scroll -.3 -.3
	}	
}

models/obj/tin_soldier/skin01
{
	

	cull disable
	{
		map models/obj/tin_soldier/skin01.tga
		rgbGen lightingdiffuse		
	}
}

models/torchiere/skin01
{
	{
		map textures/common/white.tga
	}
	{
		map models/torchiere/skin01.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
		rgbgen lightingdiffuse
	}
}

models/obj/lamp_wall02/skin01
{
	{
		map models/obj/lamp_wall02/skin01.tga
		rgbgen lightingdiffuse
	}
	{
		map models/obj/lamp_wall02/glow.tga
		blendfunc gl_one gl_one
	}
}
//chris firefly shader
models/firefly/skin01
{
	{
		map models/firefly/skin01.tga
		rgbGen lightingdiffuse
	}
	{
		map models/firefly/skin02.tga
		blendfunc add
		//rgbGen wave sin 0.6 0.4 0.5 .25
	}
}

//GIBS
models/gibs/tan/skin01
{
	{
		map models/gibs/tan/skin01.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/skin02
{
	{
		map models/gibs/tan/skin02.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/skin03
{
	{
		map models/gibs/tan/skin03.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/skin04
{
	{
		map models/gibs/tan/skin04.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/skin05
{
	{
		map models/gibs/tan/skin05.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/gskin01
{
	{
		map models/gibs/tan/gskin01.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/gskin02
{
	{
		map models/gibs/tan/gskin02.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/gibs/tan/gskin03
{
	{
		map models/gibs/tan/gskin03.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin01
{
	{
		map models/fx/gibs_gears/skin01.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin02
{
	{
		map models/fx/gibs_gears/skin02.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin03
{
	{
		map models/fx/gibs_gears/skin03.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin04
{
	{
		map models/fx/gibs_gears/skin04.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin05
{
	{
		map models/fx/gibs_gears/skin05.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin06
{
	{
		map models/fx/gibs_gears/skin06.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin07
{
	{
		map models/fx/gibs_gears/skin07.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
models/fx/gibs_gears/skin08
{
	{
		map models/fx/gibs_gears/skin08.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}
// -----------------------------------------------------

models/sky/timepieces/watch/skin01
{
	

	//cull disable
	{
		map models/sky/timepieces/watch/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA		
		rgbGen lightingdiffuse
		alphatest greaterequal .3
	}
}

models/sky/timepieces/watch/watch2
{
	

	//cull disable
	{
		map models/sky/timepieces/watch/skin01.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA		
		rgbGen lightingdiffuse		
	}
	{
		//map models/sky/timepieces/watch/skin01.tga
		map textures/effects/reflights.tga
		tcgen environment
		blendfunc add
		tcmod scale .5 .5
	}

}

//chris lamp face red
models/lamp_face01/skin01
{
	{
		map models/lamp_face01/skin01.tga
		rgbGen lightingdiffuse
	}
	{
		map models/lamp_face01/skin02.tga
		blendfunc add
		//rgbGen wave sin 0.6 0.4 0.5 .25
	}
}

models/alice/bowstraps
{
	cull disable
	{
		map models/alice/bowstraps.tga
		rgbgen lightingdiffuse
	}
}

models/branch/branch
{
	cull disable
	{
		map models/branch/branch.tga
		depthWrite
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen lightingdiffuse
	}
}
//chris black and white light for chess2
models/lamp_hanging02/bw_skin01
{
	{
		map models/lamp_hanging02/bw_skin01.tga
		rgbGen lightingdiffuse
	}
	{
		map models/lamp_hanging02/bw_skin02.tga
		blendfunc add		
	}
}

// Useobject glow stuff
models/lever1/glow
{
	{
		map models/lever1/skin01.tga
		rgbGen lightingdiffuse
	}
	{
		map models/lever1/skin01.tga
		rgbGen wave sin 0.3 .3 0 .3
		blendfunc add
	}
}

models/lever1/glowbw
{
	{
		map models/lever1/skin02.tga
		rgbGen lightingdiffuse
	}
	{
		map models/lever1/skin02.tga
		rgbGen wave sin 0.3 .3 0 .3
		blendfunc add
	}
}

models/handcrank/glow
{
	{
		map models/handcrank/skin01.tga
		rgbGen lightingdiffuse
	}
	{
		map models/handcrank/skin01.tga
		rgbGen wave sin 0.3 .3 0 .3
		blendfunc add
	}
}

models/banner01/skin01
{
	cull disable
	{
		map models/banner01/skin01.tga
		rgbgen lightingdiffuse
	}
}

models/condenser/skin01
{
	cull disable
	{
		map models/condenser/skin01.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
		depthwrite
		rgbgen lightingdiffuse
	}
}

models/condenser/goop
{
	cull disable	
	{
		map textures/liquid/wtr_blu02inv.tga
		tcmod scroll .5 .5
	}
}

models/beaker/skin02
{
	{
		map models/beaker/skin02.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}

models/obj/star/skin01
{
	{
		map models/obj/star/skin01.tga
		rgbGen lightingdiffuse
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen entity
	}
}

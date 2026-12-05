Route21_North_MapScripts::
	.byte 0

@ Topaze (05/12) : la mer du sud reste fermee tant que HEMATOWN (6e badge) n'est pas liberee.
@ Avant ce correctif, on pouvait surfer vers CHRONDROLIA juste apres le 5e badge et casser l'ordre du scenario.
Route21_North_EventScript_SeaClosed::
	goto_if_set FLAG_BADGE06_GET, Route21_North_EventScript_SeaOpen
	lockall
	msgbox Route21_North_Text_SeaClosed
	applymovement OBJ_EVENT_ID_PLAYER, Route21_North_Movement_PushBack
	waitmovement 0
	releaseall
Route21_North_EventScript_SeaOpen::
	end

Route21_North_Movement_PushBack:
	walk_up
	step_end

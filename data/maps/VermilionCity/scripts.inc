VermilionCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VermilionCity_OnFrame
	.byte 0

VermilionCity_OnFrame::
	map_script_2 VAR_MAP_SCENE_VERMILION_CITY, 2, VermilionCity_EventScript_ExitSSAnne
	map_script_2 VAR_TEMP_F, 1, VermilionCity_EventScript_FerryHint
	.2byte 0

VermilionCity_EventScript_ExitSSAnne::
	lockall
	applymovement LOCALID_PLAYER, VermilionCity_Movement_ExitSSAnne
	waitmovement 0
	setvar VAR_MAP_SCENE_VERMILION_CITY, 3
	releaseall
	end

VermilionCity_Movement_ExitSSAnne::
	walk_up
	walk_up
	step_end

VermilionCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_VERMILION_CITY
	call_if_set FLAG_GOT_HM05, VermilionCity_EventScript_HideOaksAide
	call_if_set FLAG_GOT_HM01, VermilionCity_EventScript_EastPoliceLeave
	setflag FLAG_HIDE_MEW_TRUCK
	call_if_set FLAG_TOPAZE_COUNCIL, VermilionCity_EventScript_CheckFerryHint
	call_if_set FLAG_MEW_FLED, VermilionCity_EventScript_MaybeShowMew
	end

@ Topaze: MEW hides under the delivery truck once it fled the Grenalux mine
VermilionCity_EventScript_MaybeShowMew::
	goto_if_set FLAG_FOUGHT_MEW_TRUCK, EventScript_Return
	clearflag FLAG_HIDE_MEW_TRUCK
	return

VermilionCity_EventScript_TruckDriver::
	msgbox VermilionCity_Text_TruckDriver, MSGBOX_NPC
	end

VermilionCity_EventScript_MewTruck::
	goto_if_questlog EventScript_ReleaseEnd
	special QuestLog_CutRecording
	lock
	faceplayer
	setwildbattle SPECIES_MEW, 0
	waitse
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_SPECIAL_WILD_BATTLE
	special StartLegendaryBattle
	waitstate
	clearflag FLAG_SYS_SPECIAL_WILD_BATTLE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, VermilionCity_EventScript_DefeatedMew
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, VermilionCity_EventScript_RanFromMew
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, VermilionCity_EventScript_RanFromMew
	setflag FLAG_FOUGHT_MEW_TRUCK
	setflag FLAG_HIDE_MEW_TRUCK
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	release
	end

VermilionCity_EventScript_DefeatedMew::
	setflag FLAG_FOUGHT_MEW_TRUCK
	goto EventScript_RemoveStaticMon
	end

VermilionCity_EventScript_RanFromMew::
	setvar VAR_0x8004, SPECIES_MEW
	goto EventScript_MonFlewAway
	end

VermilionCity_EventScript_EastPoliceLeave::
	setflag FLAG_TEMP_13
	return

VermilionCity_EventScript_EastPolice::
	lock
	faceplayer
	msgbox VermilionCity_Text_EastBlocked
	release
	end

VermilionCity_EventScript_HideOaksAide::
	setflag FLAG_HIDE_VERMILION_CITY_OAKS_AIDE
	return

VermilionCity_EventScript_Woman::
	msgbox VermilionCity_Text_GrimerMultipliesInSludge, MSGBOX_NPC
	end

VermilionCity_EventScript_OldMan1::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VERMILION_CITY, 3, VermilionCity_EventScript_OldMan1SSAnneLeft
	msgbox VermilionCity_Text_DidYouSeeSSAnneInHarbor
	release
	end

VermilionCity_EventScript_OldMan1SSAnneLeft::
	msgbox VermilionCity_Text_SSAnneHasDepartedForYear
	release
	end

VermilionCity_EventScript_FerrySailor::
	lock
	faceplayer
	goto_if_unset FLAG_TOPAZE_COUNCIL, VermilionCity_EventScript_FerrySailorNoTickets
	@ Topaze : le Rainbow Pass vanilla n'existe pas ; sans ca le ferry (var One Island < 5) reste "parti".
	call_if_lt VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, VermilionCity_EventScript_OpenSeviiFerry
	goto_if_set FLAG_TOPAZE_GOT_TICKETS, VermilionCity_EventScript_FerrySailorNoTickets
	msgbox VermilionCity_Text_FerryTicketsIntro
	checkitemspace ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_EventScript_FerryTicketsNoRoom
	giveitem_msg VermilionCity_Text_ReceivedMysticTicket, ITEM_MYSTIC_TICKET, 1, MUS_OBTAIN_KEY_ITEM
	giveitem_msg VermilionCity_Text_ReceivedAuroraTicket, ITEM_AURORA_TICKET, 1, MUS_OBTAIN_KEY_ITEM
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	setflag FLAG_TOPAZE_GOT_TICKETS
	msgbox VermilionCity_Text_FerryTicketsOutro
VermilionCity_EventScript_FerrySailorNoTickets::
	goto_if_eq VAR_MAP_SCENE_VERMILION_CITY, 3, VermilionCity_EventScript_CheckSeagallopPresent
	msgbox VermilionCity_Text_WelcomeToTheSSAnne
	release
	end

VermilionCity_EventScript_OpenSeviiFerry::
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 7
	return

VermilionCity_EventScript_FerryTicketsNoRoom::
	msgbox VermilionCity_Text_FerryTicketsNoRoom
	release
	end

VermilionCity_EventScript_CheckHasMysticTicket::
	goto_if_unset FLAG_ENABLE_SHIP_NAVEL_ROCK, EventScript_SetResultFalse
	checkitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, EventScript_SetResultFalse
	goto EventScript_SetResultTrue
	end

VermilionCity_EventScript_CheckHasAuroraTicket::
	goto_if_unset FLAG_ENABLE_SHIP_BIRTH_ISLAND, EventScript_SetResultFalse
	checkitem ITEM_AURORA_TICKET
	goto_if_eq VAR_RESULT, FALSE, EventScript_SetResultFalse
	goto EventScript_SetResultTrue
	end

VermilionCity_EventScript_CheckSeagallopPresent::
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, VermilionCity_EventScript_ChooseSeagallopDestRainbowPass
	goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 1, VermilionCity_EventScript_ChooseSeagallopDestTriPass
	msgbox VermilionCity_Text_TheShipSetSail
	release
	end

VermilionCity_EventScript_ChooseSeagallopDestRainbowPass::
	goto_if_questlog EventScript_ReleaseEnd
	special QuestLog_CutRecording
	call VermilionCity_EventScript_CheckHasMysticTicket
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_EventScript_HasMysticTicket
	call VermilionCity_EventScript_CheckHasAuroraTicket
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_EventScript_HasAuroraTicket
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	message VermilionCity_Text_BoardSeagallopRainbowPass
	waitmessage
	goto EventScript_SeviiDestinationsPage1
	end

VermilionCity_EventScript_HasMysticTicket::
	call VermilionCity_EventScript_CheckHasAuroraTicket
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_EventScript_HasMysticAndAuroraTickets
	call_if_unset FLAG_SHOWN_MYSTIC_TICKET, VermilionCity_EventScript_ShowMysticTicket
	message VermilionCity_Text_BoardSeagallopFerry
	waitmessage
	multichoice 17, 6, MULTICHOICE_SEVII_NAVEL, FALSE
	switch VAR_RESULT
	case 0, EventScript_SeviiDestinationsPage1
	case 1, EventScript_SailToNavelRock
	case 2, EventScript_CancelSail
	case 127, EventScript_CancelSail
	end

VermilionCity_EventScript_ShowMysticTicket::
	setflag FLAG_SHOWN_MYSTIC_TICKET
	msgbox VermilionCity_Text_OhMysticTicketTakeYouToNavelRock
	return

VermilionCity_EventScript_HasAuroraTicket::
	call_if_unset FLAG_SHOWN_AURORA_TICKET, VermilionCity_EventScript_ShowAuroraTicket
	message VermilionCity_Text_BoardSeagallopFerry
	waitmessage
	multichoice 13, 6, MULTICHOICE_SEVII_BIRTH, FALSE
	switch VAR_RESULT
	case 0, EventScript_SeviiDestinationsPage1
	case 1, EventScript_SailToBirthIsland
	case 2, EventScript_CancelSail
	case 127, EventScript_CancelSail
	end

VermilionCity_EventScript_ShowAuroraTicket::
	setflag FLAG_SHOWN_AURORA_TICKET
	msgbox VermilionCity_Text_OhAuroraTicketTakeYouToBirthIsland
	return

VermilionCity_EventScript_HasMysticAndAuroraTickets::
	call_if_unset FLAG_SHOWN_MYSTIC_TICKET, VermilionCity_EventScript_ShowMysticTicket
	call_if_unset FLAG_SHOWN_AURORA_TICKET, VermilionCity_EventScript_ShowAuroraTicket
	message VermilionCity_Text_BoardSeagallopFerry
	waitmessage
	multichoice 13, 5, MULTICHOICE_SEVII_NAVEL_BIRTH, FALSE
	switch VAR_RESULT
	case 0, EventScript_SeviiDestinationsPage1
	case 1, EventScript_SailToNavelRock
	case 2, EventScript_SailToBirthIsland
	case 3, EventScript_CancelSail
	case 127, EventScript_CancelSail
	end

EventScript_SailToNavelRock::
	msgbox VermilionCity_Text_Seagallop10Departing
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	setvar VAR_0x8006, SEAGALLOP_NAVEL_ROCK
	goto EventScript_SetSail
	end

EventScript_SailToBirthIsland::
	msgbox VermilionCity_Text_Seagallop12Departing
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	setvar VAR_0x8006, SEAGALLOP_BIRTH_ISLAND
	goto EventScript_SetSail
	end

VermilionCity_EventScript_ChooseSeagallopDestTriPass::
	message VermilionCity_Text_BoardSeagallopTriPass
	waitmessage
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	multichoice 19, 5, MULTICHOICE_SEAGALLOP_123, FALSE
	switch VAR_RESULT
	case 0, EventScript_SailToOneIsland2
	case 1, EventScript_SailToTwoIsland2
	case 2, EventScript_SailToThreeIsland2
	case 3, EventScript_CancelSail
	case 127, EventScript_CancelSail
	end

@ Unreachable
Vermilion_EventScript_Unused::
	release
	end

VermilionCity_EventScript_CheckTicketLeft::
	lockall
	goto VermilionCity_EventScript_CheckTicket
	end

VermilionCity_EventScript_CheckTicketRight::
	lockall
	goto VermilionCity_EventScript_CheckTicket
	end

VermilionCity_EventScript_ExitedTicketCheck::
	lockall
	setvar VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER, 0
	releaseall
	end

VermilionCity_EventScript_CheckTicket::
	@ Topaze: the ticket is checked only once (FLAG_SHOWN_SS_TICKET); the ferry scene (3) is unchanged
	goto_if_eq VAR_MAP_SCENE_VERMILION_CITY, 3, VermilionCity_EventScript_CheckTicketMain
	goto_if_set FLAG_SHOWN_SS_TICKET, VermilionCity_EventScript_TicketAlreadyChecked
VermilionCity_EventScript_CheckTicketMain::
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_VERMILION_FERRY_SAILOR, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto_if_eq VAR_MAP_SCENE_VERMILION_CITY, 3, VermilionCity_EventScript_CheckSeagallopPresentTrigger
	msgbox VermilionCity_Text_DoYouHaveATicket
	goto_if_unset FLAG_GOT_SS_TICKET, VermilionCity_EventScript_DontHaveSSTicket
	msgbox VermilionCity_Text_FlashedSSTicket
	setflag FLAG_SHOWN_SS_TICKET
	setvar VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER, 1
	releaseall
	end

VermilionCity_EventScript_TicketAlreadyChecked::
	setvar VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER, 1
	releaseall
	end

VermilionCity_EventScript_DontHaveSSTicket::
	msgbox VermilionCity_Text_DontHaveNeededSSTicket
	closemessage
	goto VermilionCity_EventScript_WalkUpPier
	end

VermilionCity_EventScript_CheckSeagallopPresentTrigger::
	setvar VAR_0x8004, SEAGALLOP_VERMILION_CITY
	goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, VermilionCity_EventScript_ChooseSeagallopDestRainbowPass
	goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 1, VermilionCity_EventScript_ChooseSeagallopDestTriPass
	msgbox VermilionCity_Text_TheShipSetSail
	closemessage
	goto VermilionCity_EventScript_WalkUpPier
	end

VermilionCity_EventScript_Sailor::
	msgbox VermilionCity_Text_SSAnneVisitsOnceAYear, MSGBOX_NPC
	end

@ Topaze (05/12) : la Route 2 a ete redessinee et son batiment est n'existe plus : l'assistant de CHEN donne
@ lui-meme la CS05 (FLASH, indispensable au Tunnel Roche) au lieu d'envoyer le joueur sur la Route 2 (le RADAR vient du coach).
VermilionCity_EventScript_OaksAide::
	lock
	faceplayer
	goto_if_unset FLAG_GOT_HM05, Route2_EastBuilding_EventScript_Aide
	setflag FLAG_TALKED_TO_OAKS_AIDE_IN_VERMILION
	msgbox Route2_EastBuilding_Text_ExplainHM05
	release
	end

VermilionCity_EventScript_OldMan2::
	msgbox VermilionCity_Text_BuildingOnThisLand, MSGBOX_NPC
	end

VermilionCity_EventScript_Machop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox VermilionCity_Text_Machop
	waitmoncry
	msgbox VermilionCity_Text_MachopStompingLandFlat
	release
	end

VermilionCity_EventScript_CitySign::
	msgbox VermilionCity_Text_CitySign, MSGBOX_SIGN
	end

VermilionCity_EventScript_SnorlaxNotice::
	msgbox VermilionCity_Text_SnorlaxBlockingRoute12, MSGBOX_SIGN
	end

VermilionCity_EventScript_PokemonFanClubSign::
	msgbox VermilionCity_Text_PokemonFanClubSign, MSGBOX_SIGN
	end

VermilionCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_LTSURGE, 0
	msgbox VermilionCity_Text_GymSign
	releaseall
	end

VermilionCity_EventScript_HarborSign::
	msgbox VermilionCity_Text_VermilionHarbor, MSGBOX_SIGN
	end

@ Topaze, fin 2 « Le Refuge » : poste 5/16 (ELISE) — livraison d'objets, recompense : Beldum
VermilionCity_EventScript_Refuge::
	lock
	faceplayer
	goto_if_ne VAR_TOPAZE_ENDING, 2, VermilionCity_EventScript_RefugeIdle
	goto_if_gt VAR_REFUGE_STAGE, 4, VermilionCity_EventScript_RefugeDone
	goto_if_lt VAR_REFUGE_STAGE, 4, VermilionCity_EventScript_RefugeEarly
	checkitem ITEM_REVIVE, 2
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_EventScript_RefugeOffer
	msgbox VermilionCity_Text_RefAsk
	release
	end

VermilionCity_EventScript_RefugeOffer::
	msgbox VermilionCity_Text_RefOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VermilionCity_EventScript_RefugeRefuse
	removeitem ITEM_REVIVE, 2
	goto VermilionCity_EventScript_RefugeReward
	end

VermilionCity_EventScript_RefugeRefuse::
	msgbox VermilionCity_Text_RefNo
	release
	end

VermilionCity_EventScript_RefugeReward::
	msgbox VermilionCity_Text_RefGives
	givemon SPECIES_BELDUM, 0
	addvar VAR_REFUGE_STAGE, 1
	msgbox VermilionCity_Text_RefAfter
	release
	end

VermilionCity_EventScript_RefugeEarly::
	msgbox VermilionCity_Text_RefEarly
	release
	end

VermilionCity_EventScript_RefugeDone::
	msgbox VermilionCity_Text_RefDone
	release
	end

VermilionCity_EventScript_RefugeIdle::
	msgbox VermilionCity_Text_RefIdle
	release
	end

@ Topaze: indice automatique post-game (le marin du ferry a quelque chose pour le joueur)
VermilionCity_EventScript_CheckFerryHint::
	goto_if_set FLAG_HINT_APATIA_FERRY, EventScript_Return
	setvar VAR_TEMP_F, 1
	return

VermilionCity_EventScript_FerryHint::
	lockall
	setflag FLAG_HINT_APATIA_FERRY
	setvar VAR_TEMP_F, 0
	msgbox VermilionCity_Text_FerryHint
	releaseall
	end

VermilionCity_EventScript_CellWitness::
	lock
	faceplayer
	goto_if_set FLAG_TOPAZE_CELL_VERMILION, VermilionCity_EventScript_CellWitnessDone
	goto_if_defeated TRAINER_BUG_MANIAC, VermilionCity_EventScript_CellWitnessHalf
	msgbox VermilionCity_Text_CellWitness, MSGBOX_DEFAULT
	release
	end

VermilionCity_EventScript_CellWitnessHalf::
	msgbox VermilionCity_Text_CellWitnessHalf, MSGBOX_DEFAULT
	release
	end

VermilionCity_EventScript_CellWitnessDone::
	msgbox VermilionCity_Text_CellWitnessDone, MSGBOX_DEFAULT
	release
	end

VermilionCity_Text_CellWitness::
	.string "The harbor is busy, so nobody asks"
	.string "who rents that house.\p"
	.string "But dockers talk. Crates arrive at"
	.string "night and ship out before dawn.$"

VermilionCity_Text_CellWitnessHalf::
	.string "You got in. Good. The back wall"
	.string "is where they keep their count.$"

VermilionCity_Text_CellWitnessDone::
	.string "The night ships stopped.\p"
	.string "Funny. The captain looks relieved"
	.string "and worried at once.$"

@ Topaze: quete (THE SAILOR'S PEARL)
VermilionCity_EventScript_TQ::
	lock
	faceplayer
	goto_if_set FLAG_TOPAZE_TQ_VERMILIONCITY, VermilionCity_EventScript_TQ_Done
	checkitem ITEM_BIG_PEARL, 1
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_EventScript_TQ_Ask
	checkitemspace ITEM_MYSTIC_WATER, 1
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_EventScript_TQ_NoRoom
	removeitem ITEM_BIG_PEARL, 1
	setflag FLAG_TOPAZE_TQ_VERMILIONCITY
	msgbox VermilionCity_Text_TQ_Ok
	giveitem ITEM_MYSTIC_WATER, 1
	release
	end

VermilionCity_EventScript_TQ_Ask::
	msgbox VermilionCity_Text_TQ_Ask
	release
	end

VermilionCity_EventScript_TQ_Done::
	msgbox VermilionCity_Text_TQ_Done
	release
	end

VermilionCity_EventScript_TQ_NoRoom::
	msgbox VermilionCity_Text_TQ_NoRoom
	release
	end

@ Topaze: objets caches (panneaux a script, drapeaux hors plage moteur)
VermilionCity_EventScript_TopazeFind0::
	lock
	goto_if_set FLAG_TOPAZE_HID_TOWN_VERMILIONCITY, VermilionCity_EventScript_TopazeFind0_Done
	checkitemspace ITEM_ELIXIR, 1
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_EventScript_TopazeFind0_Full
	giveitem ITEM_ELIXIR, 1
	setflag FLAG_TOPAZE_HID_TOWN_VERMILIONCITY
	release
	end

VermilionCity_EventScript_TopazeFind0_Done::
	release
	end

VermilionCity_EventScript_TopazeFind0_Full::
	msgbox VermilionCity_Text_TopazeFindFull
	release
	end


VermilionCity_Text_TopazeFindFull::
	.string "Something shines here, but your BAG\n"
	.string "is full.$"

@ Topaze: tableau d'avis (ou trouver les rares)
VermilionCity_EventScript_NoticeBoard::
	msgbox VermilionCity_Text_NoticeBoard, MSGBOX_SIGN
	end

VermilionCity_Text_NoticeBoard::
	.string "WANTED: RELICANTH: EAST RESERVE.\n"
	.string "ZANGOOSE: WEST RESERVE. SEVIPER:\p"
	.string "WEST RESERVE.$"

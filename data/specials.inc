.macro def_special ptr
.global SPECIAL_\ptr
.set SPECIAL_\ptr, __special__
.set __special__, __special__ + 1
	.4byte \ptr
	.endm

.set __special__, 0
	.align 2
gSpecials::
	def_special HealPlayerParty
	def_special SetCableClubWarp
	def_special DoCableClubWarp
	def_special ReturnFromLinkRoom
	def_special CleanupLinkRoomState
	def_special ExitLinkRoom
	def_special NullFieldSpecial  @ Secret Base specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special TryBattleLinkup
	def_special TryTradeLinkup
	def_special TryRecordMixLinkup
	def_special CloseLink
	def_special EnterColosseumPlayerSpot
	def_special EnterTradeSeat
	def_special StartWiredCableClubTrade
	def_special CableClub_AskSaveTheGame
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special SavePlayerParty
	def_special LoadPlayerParty
	def_special ChooseHalfPartyForBattle
	def_special Script_ShowLinkTrainerCard
	def_special NullFieldSpecial  @ Berry Tree specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special IsEnigmaBerryValid
	def_special GetTrainerBattleMode
	def_special ShowTrainerIntroSpeech
	def_special ShowTrainerCantBattleSpeech
	def_special Script_HasTrainerBeenFought
	def_special EndTrainerApproach
	def_special PlayTrainerEncounterMusic
	def_special ShouldTryRematchBattle
	def_special IsTrainerReadyForRematch
	def_special StartRematchBattle
	def_special ShowPokemonStorageSystemPC
	def_special HasEnoughMonsForDoubleBattle
	def_special NullFieldSpecial  @ Hoenn TV specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special HasLeadMonBeenRenamed
	def_special NullFieldSpecial  @ Contest specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special TryContestLinkup
	def_special Field_AskSaveTheGame
	def_special DoWateringBerryTreeAnim
	def_special ShowEasyChatScreen
	def_special ShowEasyChatMessage
	def_special NullFieldSpecial  @ Mauville Man specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special GetHeracrossSizeRecordInfo
	def_special CompareHeracrossSize
	def_special GetMagikarpSizeRecordInfo
	def_special CompareMagikarpSize
	def_special NameRaterWasNicknameChanged
	def_special BufferMonNickname
	def_special IsMonOTIDNotPlayers
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special BufferRandomHobbyOrLifestyleString
	def_special NullFieldSpecial
	def_special RegisteredItemHandleBikeSwap
	def_special CalculatePlayerPartyCount
	def_special CountPartyNonEggMons
	def_special CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	def_special NullFieldSpecial  @ Contest specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial  @ Mauville Gym specials
	def_special NullFieldSpecial
	def_special ShowFieldMessageStringVar4
	def_special DrawWholeMapView
	def_special GetPlayerXY
	def_special NullFieldSpecial  @ Mauville/Petalburg Gym specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special GetPlayerTrainerIdOnesDigit
	def_special BufferBigGuyOrBigGirlString
	def_special BufferSonOrDaughterString
	def_special SetHiddenItemFlag
	def_special NullFieldSpecial  @ Cable Car specials
	def_special NullFieldSpecial
	def_special Overworld_PlaySpecialMapMusic
	def_special NullFieldSpecial  @ Wall Clock specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special StartOldManTutorialBattle
	def_special ChangePokemonNickname
	def_special ChoosePartyMon
	def_special NullFieldSpecial  @ Berry Blender/Roulette specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special Script_IsFanClubMemberFanOfPlayer
	def_special Script_GetNumFansOfPlayerInTrainerFanClub
	def_special Script_BufferFanClubTrainerName
	def_special Script_TryLoseFansFromPlayTimeAfterLinkBattle
	def_special Script_TryLoseFansFromPlayTime
	def_special Script_SetPlayerGotFirstFans
	def_special Script_UpdateTrainerFanClubGameClear
	def_special Script_TryGainNewFanFromCounter
	def_special RockSmashWildEncounter
	def_special NullFieldSpecial  @ Gabby and Ty specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special GetBattleOutcome
	def_special GetDaycareMonNicknames
	def_special GetDaycareState
	def_special RejectEggFromDayCare
	def_special GiveEggFromDaycare
	def_special SetDaycareCompatibilityString
	def_special GetSelectedMonNicknameAndSpecies
	def_special StoreSelectedPokemonInDaycare
	def_special ChooseSendDaycareMon
	def_special ShowDaycareLevelMenu
	def_special GetNumLevelsGainedFromDaycare
	def_special GetDaycareCost
	def_special TakePokemonFromDaycare
	def_special ScriptHatchMon
	def_special EggHatch
	def_special DaycareMonReceivedMail
	def_special ShowBattleRecords
	def_special IsEnoughForCostInVar0x8005
	def_special SubtractMoneyFromVar0x8005
	def_special TryFieldPoisonWhiteOut
	def_special SetCB2WhiteOut
	def_special NullFieldSpecial  @ Rotating gate puzzle specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial  @ SS Tidal specials
	def_special NullFieldSpecial
	def_special EnterSafariMode
	def_special ExitSafariMode
	def_special NullFieldSpecial  @ Misc Hoenn specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special GetPokedexCount
	def_special GetProfOaksRatingMessage
	def_special AnimatePcTurnOn
	def_special AnimatePcTurnOff
	def_special GetElevatorFloor
	def_special NullFieldSpecial  @ Lottery Corner specials
	def_special NullFieldSpecial
	def_special ChooseMonForMoveRelearner
	def_special SelectMoveDeleterMove
	def_special MoveDeleterForgetMove
	def_special BufferMoveDeleterNicknameAndMove
	def_special GetNumMovesSelectedMonHas
	def_special TeachMoveRelearnerMove
	def_special NullFieldSpecial  @ Hoenn Cycling Road specials
	def_special NullFieldSpecial
	def_special GetPlayerAvatarBike
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special GetLeadMonFriendship
	def_special BattleTowerMapScript2
	def_special ChooseNextBattleTowerTrainer
	def_special CheckPartyBattleTowerBanlist
	def_special PrintBattleTowerTrainerGreeting
	def_special BufferEReaderTrainerGreeting
	def_special StartSpecialBattle
	def_special SetBattleTowerProperty
	def_special BattleTowerUtil
	def_special SetBattleTowerParty
	def_special SaveBattleTowerProgress
	def_special BattleTower_SoftReset
	def_special DetermineBattleTowerPrize
	def_special GiveBattleTowerPrize
	def_special AwardBattleTowerRibbons
	def_special ChooseBattleTowerPlayerParty
	def_special ValidateEReaderTrainer
	def_special NullFieldSpecial
	def_special ReducePlayerPartyToThree
	def_special BedroomPC
	def_special PlayerPC
	def_special ShowTownMap
	def_special GetInGameTradeSpeciesInfo
	def_special CreateInGameTradePokemon
	def_special DoInGameTradeScene
	def_special GetTradeSpecies
	def_special NullFieldSpecial  @ Misc Hoenn specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special CreatePCMenu
	def_special HallOfFamePCBeginFade
	def_special ShowDiploma
	def_special NullFieldSpecial  @ Check lead mon Contest strength specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special LookThroughPorthole
	def_special DoSoftReset
	def_special EnterHallOfFame
	def_special AnimateElevator
	def_special NullFieldSpecial  @ ShowGlassWorkshopMenu
	def_special SpawnCameraObject
	def_special RemoveCameraObject
	def_special NullFieldSpecial  @ Misc Hoenn specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special BufferEReaderTrainerName
	def_special GetRandomSlotMachineId
	def_special GetPlayerFacingDirection
	def_special NullFieldSpecial  @ Abandoned Ship room key specials
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special LeadMonHasEffortRibbon
	def_special GiveLeadMonEffortRibbon
	def_special AreLeadMonEVsMaxedOut
	def_special Script_FacePlayer
	def_special Script_ClearHeldMovement
	def_special InitRoamer
	def_special NullFieldSpecial
	def_special PlayerHasGrassPokemonInParty
	def_special DaemonsPartyHasStarr
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special IsStarterFirstStageInParty
	def_special NullFieldSpecial
	def_special IsThereRoomInAnyBoxForMorePokemon
	def_special NullFieldSpecial
	def_special DrawElevatorCurrentFloorWindow
	def_special NullFieldSpecial
	def_special IsPokerusInParty
	def_special SetIcefallCaveCrackedIceMetatiles
	def_special ShakeScreen
	def_special StartGroudonKyogreBattle
	def_special StartLegendaryBattle
	def_special StartRegiBattle
	def_special SetUpTrainerMovement
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special StartDroughtWeatherBlend
	def_special DoDiveWarp
	def_special DoFallWarp
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special SetEReaderTrainerGfxId
	def_special StartSouthernIslandBattle
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special GetPartyMonSpecies
	def_special IsSelectedMonEgg
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special LoadPlayerBag
	def_special Script_FadeOutMapMusic
	def_special NullFieldSpecial
	def_special NullFieldSpecial
	def_special HasAllKantoMons
	def_special IsMonOTNameNotPlayers
	def_special NullFieldSpecial
	def_special Dummy_TryEnableBravoTrainerBattleTower
	def_special DoesPartyHaveEnigmaBerry
	def_special NullFieldSpecial
	def_special SetPostgameFlags
	def_special StartMarowakBattle
	def_special ForcePlayerOntoBike
	def_special ListMenu
	def_special ReturnToListMenu
	def_special Notebook_HasEntries
	def_special Notebook_ChooseSection
	def_special Notebook_ChooseEntry
	def_special Notebook_LoadEntry
	def_special Notebook_ReadEntry
	def_special Notebook_ReadFlagEntry
	def_special Notebook_ShowOnMap
	def_special Textbook_Open
	def_special Guide_Open
	def_special Guide_OpenBoardCopy
	def_special Subtle_Open
	def_special Hermetic_Open
	def_special Hermetic_IsNight
	def_special DaemonsRepaintPlayerShoes
	def_special SingingFir_Sing
	def_special Play_ShouldHear
	def_special Play_Hear
	def_special Play_BufferSongKey
	def_special Play_Bell
	def_special Play_ShowDayBanner
	def_special Play_NoteFled
	def_special Play_LightNexus
	def_special DaemonsGlitch
	def_special DaemonsHoldsEveryUnderstanding
	def_special DaemonsDreamCountHeal
	def_special DaemonsDreamTell
	def_special DaemonsDreamDeclined
	def_special DaemonsDreamSayLed
	def_special School_OpenExam
	def_special School_ExamInProgress
	def_special School_BufferExamResult
	def_special School_ShowDiploma
	def_special DoPicboxCancel
	def_special SetVermilionTrashCans
	def_special SeafoamIslandsB4F_CurrentDumpsPlayerOnLand
	def_special SampleResortGorgeousMonAndReward
	def_special CheckAddCoins
	def_special GetDaycarePokemonCount
	def_special CloseElevatorCurrentFloorWindow
	def_special ForcePlayerToStartSurfing
	def_special GetStarterSpecies
	def_special SetSeenMon
	def_special VsSeekerResetObjectMovementAfterChargeComplete
	def_special ShouldShowBoxWasFullMessage
	def_special ChangeBoxPokemonNickname
	def_special UpdateTrainerCardPhotoIcons
	def_special StickerManGetBragFlags
	def_special SetUsedPkmnCenterQuestLogEvent
	def_special IsWirelessAdapterConnected
	def_special TryBecomeLinkLeader
	def_special TryJoinLinkGroup
	def_special RunUnionRoom
	def_special ShowWirelessCommunicationScreen
	def_special EnableNationalPokedex
	def_special SetWalkingIntoSignVars
	def_special DisableMsgBoxWalkaway
	def_special VsSeekerFreezeObjectsAfterChargeComplete
	def_special SetFlavorTextFlagFromSpecialVars
	def_special UpdatePickStateFromSpecialVar8005
	def_special OverworldWhiteOutGetMoneyLoss
	def_special PutMonInRoute5Daycare
	def_special GetCostToWithdrawRoute5DaycareMon
	def_special IsThereMonInRoute5Daycare
	def_special GetNumLevelsGainedForRoute5DaycareMon
	def_special TakePokemonFromRoute5Daycare
	def_special DoSeagallopFerryScene
	def_special DoesPlayerPartyContainSpecies
	def_special Script_SetHelpContext
	def_special BackupHelpContext
	def_special RestoreHelpContext
	def_special ValidateSavedWonderCard
	def_special SetUnlockedPokedexFlags
	def_special InitUnionRoom
	def_special BufferUnionRoomPlayerName
	def_special QuestLog_StartRecordingInputsAfterDeferredEvent
	def_special GetMartClerkObjectId
	def_special GetMysteryGiftCardStat
	def_special GetQuestLogState
	def_special QuestLog_CutRecording
	def_special WonderNews_GetRewardInfo
	def_special GetPCBoxToSendMon
	def_special OpenMuseumFossilPic
	def_special CloseMuseumFossilPic
	def_special ChooseMonForMoveTutor
	def_special ChooseMonForWirelessMinigame
	def_special SetBattledTrainerFlag
	def_special SetHelpContextForMap
	def_special DoSSAnneDepartureCutscene
	def_special IsPokemonJumpSpeciesInParty
	def_special IsNationalPokedexEnabled
	def_special CallTrainerTowerFunc
	def_special ShowPokemonJumpRecords
	def_special BufferTMHMMoveName
	def_special DaisyMassageServices
	def_special HelpSystem_Disable
	def_special HelpSystem_Enable
	def_special SetPostgameFlags
	def_special HasAtLeastOneBerry
	def_special DisplayBerryPowderVendorMenu
	def_special RemoveBerryPowderVendorMenu
	def_special Script_HasEnoughBerryPowder
	def_special Script_TakeBerryPowder
	def_special PrintPlayerBerryPowderAmount
	def_special DoPokemonLeagueLightingEffect
	def_special ShowBerryCrushRankings
	def_special CapeBrinkGetMoveToTeachLeadPokemon
	def_special HasLearnedAllMovesFromCapeBrinkTutor
	def_special DoCredits
	def_special ShowDodrioBerryPickingRecords
	def_special DrawSeagallopDestinationMenu
	def_special GetSelectedSeagallopDestination
	def_special GetSeagallopNumber
	def_special GetPlayerFacingDirection
	def_special DoDeoxysTriangleInteraction
	def_special SetDeoxysTrianglePalette
	def_special IsPlayerLeftOfVermilionSailor
	def_special IsBadEggInParty
	def_special ReadTrainerTowerAndValidate
	def_special HasAllMons
	def_special IsPlayerNotInTrainerTowerLobby
	def_special BrailleCursorToggle
	def_special Script_ResetUnionRoomTrade
	def_special PlayerPartyContainsSpeciesWithPlayerID
	def_special AnimateTeleporterHousing
	def_special IsDodrioInParty
	def_special AnimateTeleporterCable
	def_special InitElevatorFloorSelectMenuPos
	def_special UpdateLoreleiDollCollection
	def_special LoopWingFlapSound
	def_special CreateEnemyEventMon
	def_special Terminal_OpenCodeScreen
	def_special Terminal_CheckCode
	def_special Terminal_BufferPlayTime
	def_special Terminal_RandomNoRepeat
	def_special Terminal_PlayDayNote
	def_special School_LiftLampBlue
	def_special School_CountPaperMisses
	def_special School_OpenFeedback
	def_special DaemonsDebug_EventsStart   @ T-394
	def_special DaemonsDebug_EventsChoose
	def_special DaemonsDebug_EventsDo
	def_special DaemonsDebug_EventsAsk
	def_special DaemonsDebug_EventsNotDone
	def_special DaemonsHolidayGiftBegin   @ T-416
	def_special DaemonsHolidayGift
	def_special DaemonsHolidayGiftTaken
	def_special DaemonsHolidayGiftWaits
	def_special DaemonsHolidayVisitorComes   @ T-416 P4
	def_special DaemonsHouse_ReadTake   @ T-427
	def_special DaemonsHouse_PlacePlants
	def_special DaemonsHouse_PlantHere
	def_special DaemonsHouse_RecordFall   @ T-427: the take freezes at the fall
	def_special DaemonsHouse_ReadTakeAtFall
	def_special Follower_Talk   @ T-18 P2
	def_special Follower_SceneHide   @ T-18 P3: hidefollower
	def_special Follower_SceneShow   @ T-18 P3: showfollower
	def_special Feelings_CheckpointHeal   @ T-431: after HealPlayerParty at a CHECKPOINT
	def_special Feelings_RemnantCalmed    @ T-433: DAEMON TOWER 6F, the REMNANT's spirit calmed
	def_special DaemonsCast_Season            @ T-439: the cast's small jobs (src/daemons_cast.c)
	def_special DaemonsCast_FollowerSpecies
	def_special DaemonsCast_MynahTip
	def_special DaemonsCast_ErmineAsks
	def_special DaemonsCast_ErminePaid
	def_special DaemonsCast_ProteusShape
	def_special DaemonsCast_ProteusShift
	def_special Daemons_TryCarriedMoves      @ T-455
	def_special Daemons_OfferCarriedMoves    @ T-455
	def_special DaemonsSounding              @ T-458
	def_special Hatter_ClocksAreRight        @ T-485: OSRIC HATTER's clocks are right, 3:30-3:59 (specialvar)
	def_special Hatter_Glitch                @ T-486: the house's glitch, 3:00-3:59, by the minute (specialvar: TRUE if it began)
	def_special Spellbook_Choose             @ T-483 (5): the SPELLBOOK's list (waitstate); VAR_RESULT the spell, 127 for B
	def_special Spellbook_Cast               @ T-483 (5): casts VAR_RESULT's spell; what it did in gStringVar4
	def_special Spellbook_TakeNews           @ T-483 (5): a spell came off the page while the book was open (specialvar)
	def_special Spellbook_Draw               @ T-483 (5): THE PULL's step, after a cast (waitstate)
	def_special Spirits_PlayCrossing         @ T-519: SPIRITS, a crossing's screen (waitstate)
	def_special Eudaimon_Open                @ T-519 item 2: THE EUDAIMON LAYER, at its cover (waitstate)
	def_special Eudaimon_LarkSits            @ T-519 item 2: the LARK is under the fir (specialvar)
	def_special Mending_AtTower              @ T-519 item 2: in DAEMON TOWER before the mending, which halves are held (specialvar)
	def_special Mending_Deepen               @ T-519 item 2: a half's tint deepens, then settles (waitstate; VAR_0x8004 the half)
	def_special Mending_Mend                 @ T-519 item 3: the two halves mended, the burst (waitstate)
	def_special Spellbook_Opens              @ T-519 item 4: the SPELLBOOK opens now (specialvar)
	def_special Unity_Open                   @ T-519 item 3: THE UNITY BOOK, at its cover (waitstate)
	def_special Eudaimon_LarkWait            @ T-519 item 2: sitting with her; VAR_RESULT TRUE if it was sat out (waitstate)
	def_special Aurora_DawnChorus             @ T-528 (d): the dawn chorus is singing here (specialvar)
	def_special Aurora_FoxSays                @ T-528 (e): TULIKKO's line, 0-3 (specialvar)
	def_special BlankTablet_Begin             @ T-547: THE BLANK TABLET, the face by the side stood on
	def_special BlankTablet_Next              @ T-547: the next page in gStringVar4 (specialvar), FALSE when read
	def_special OldToad_Line                  @ T-547: the old toad's one line, in gStringVar4
	def_special Daemons_TryTouchGift          @ T-575: TOUCH, a gift's read
	def_special Origin_Open                  @ T-533: THE ORIGIN OF A DAEMON, at its cover (waitstate)
	def_special Compass_Open                 @ T-586: DAVID's COMPASS, its rose (waitstate)
	def_special Compass_CurrentMap           @ T-586: the map stood on, as MAP_*, in VAR_RESULT (special, not specialvar)
	def_special Daemons_TouchStone           @ T-585: the magpie's cold stone, TOUCH's read (special, not specialvar)
	def_special SingingFir_SingBar           @ T-585: the fir hums its first bar only (waitstate), VAR_0x8004 in key
	def_special Follower_BufferSinger        @ T-596: the follower's name in STR_VAR_1; it turns to the player
	def_special Follower_SingAsked           @ T-596: it sings its song as it knows it (waitstate; B stops it)
	def_special Follower_SummonArrive        @ T-598: VAR_0x8004 comes to its song and sings (waitstate); VAR_RESULT: a QUOTATION in gStringVar4
	def_special Follower_SummonLeave         @ T-598: ...and goes (waitstate)
	def_special DaemonSong_SingAlmost        @ T-613: VAR_0x8004's hook, flat (waitstate): ALMOST
	def_special Shadow_Open                  @ T-606: THE SPELL LEFT RUNNING, at its cover (waitstate)
	def_special DaemonsWire_Ask              @ T-621: THE WIRE spike (waitstate): VAR_RESULT TRUE when a host wrote the line into gStringVar4
	def_special WireMailbox_Open             @ T-630: THE TELEPHONE picked up: VAR_RESULT quiet 0 / nothing new 1 / new 2, VAR_0x8004 and STR_VAR_1 the count
	def_special WireMailbox_Play             @ T-630: message VAR_0x8005 into gStringVar4; VAR_RESULT FALSE past the last
	def_special WireMailbox_Ack              @ T-630: every message heard: the ack into the outbox (sector 31)
	def_special WireMailbox_CallOut          @ T-628: the player calls out down the line: an event in the outbox
	def_special Daemicom_OpenBook            @ T-622: one of the DAEMICOM's four books, VAR_0x8004 0-3, at its cover (waitstate)
gSpecialsEnd::

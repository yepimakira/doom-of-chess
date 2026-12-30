//
// Copyright(C) 1993-1996 Id Software, Inc.
// Copyright(C) 2005-2014 Simon Howard
//
// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU General Public License
// as published by the Free Software Foundation; either version 2
// of the License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// DESCRIPTION:
//	Printed strings for translation.
//	English language support (default).
//

#ifndef __D_ENGLSH__
#define __D_ENGLSH__

//
//	Printed strings for translation
//

//
// D_Main.C
//
#define D_DEVSTR	"Development mode ON.\n"
#define D_CDROM	"CD-ROM Version: default.cfg from c:\\doomdata\n"

//
//	M_Menu.C
//
#define PRESSKEY 	"press a key."
#define PRESSYN 	"press y or n."
#define QUITMSG	"are you sure you want to\nquit this great game?"
#define LOADNET 	"you can't do load while in a net game!\n\n"PRESSKEY
#define QLOADNET	"you can't quickload during a netgame!\n\n"PRESSKEY
#define QSAVESPOT	"you haven't picked a quicksave slot yet!\n\n"PRESSKEY
#define SAVEDEAD 	"you can't save if you aren't playing!\n\n"PRESSKEY
#define QSPROMPT 	"quicksave over your game named\n\n'%s'?\n\n"PRESSYN
#define QLPROMPT	"do you want to quickload the game named\n\n'%s'?\n\n"PRESSYN

#define NEWGAME	\
"you can't start a new game\n"\
"while in a network game.\n\n"PRESSKEY

#define NIGHTMARE	\
"are you sure? this skill level\n"\
"isn't even remotely fair.\n\n"PRESSYN

#define SWSTRING	\
"this is the shareware version of doom.\n\n"\
"you need to order the entire trilogy.\n\n"PRESSKEY

#define MSGOFF	"Messages OFF"
#define MSGON		"Messages ON"
#define NETEND	"you can't end a netgame!\n\n"PRESSKEY
#define ENDGAME	"are you sure you want to end the game?\n\n"PRESSYN

#define DOSY		"(press y for the title screen)"

#define DETAILHI	"High detail"
#define DETAILLO	"Low detail"
#define GAMMALVL0	"Gamma correction OFF"
#define GAMMALVL1	"Gamma correction level 1"
#define GAMMALVL2	"Gamma correction level 2"
#define GAMMALVL3	"Gamma correction level 3"
#define GAMMALVL4	"Gamma correction level 4"
#define EMPTYSTRING	"empty slot"

//
//	P_inter.C
//
#define GOTARMOR	"Put on a force field vest."
#define GOTMEGA	"Put on the mega force field!"
#define GOTHTHBONUS	"Health boosted!"
#define GOTARMBONUS	"Armor boosted!"
#define GOTSTIM	"Took a health refill."
#define GOTMEDINEED	"Large refill. Never give up!"
#define GOTMEDIKIT	"Took a large health refill."
#define GOTSUPER	"Ectoplasmic surge!"

#define GOTBLUECARD	"Blue passcard secured!"
#define GOTYELWCARD	"Yellow passcard secured!"
#define GOTREDCARD	"Red passcard secured!"
#define GOTBLUESKUL	"Blue skeleton key secured!"
#define GOTYELWSKUL	"Yellow skeleton key secured!"
#define GOTREDSKULL	"Red skeleton key secured!"

#define GOTINVUL	"Vanguard of the gods!"
#define GOTBERSERK	"Smash them to pieces!"
#define GOTINVIS	"Invisibility!"
#define GOTSUIT	"Rescue operations suit."
#define GOTMAP	"Area survey map."
#define GOTVISOR	"Low-light goggles."
#define GOTMSPHERE	"Negentropic surge!"

#define GOTCLIP	"Picked up some bullets."
#define GOTCLIPBOX	"Picked up a case of bullets."
#define GOTROCKET	"Picked up a missile."
#define GOTROCKBOX	"Picked up a crate of missiles."
#define GOTCELL	"Picked up an energy recharge."
#define GOTCELLBOX	"Got a large recharge."
#define GOTSHELLS	"Got some shotgun shells."
#define GOTSHELLBOX	"Got a box of shells."
#define GOTBACKPACK	"Got an ammo backpack!"

#define GOTBFG9000	"Got the SKAG 1337!"
#define GOTCHAINGUN	"Got the minigun!"
#define GOTCHAINSAW	"Got the ripsaw!"
#define GOTLAUNCHER	"Got the missile launcher!"
#define GOTPLASMA	"Got the polaric weapon!"
#define GOTSHOTGUN	"Got the pump-action shotgun!"
#define GOTSHOTGUN2	"Got the double shotgun!"

//
// P_Doors.C
//
#define PD_BLUEO	"Blue key needed."
#define PD_REDO	"Red key needed."
#define PD_YELLOWO	"Yellow key needed."
#define PD_BLUEK	"This door needs a blue key."
#define PD_REDK	"Red key needed for this door."
#define PD_YELLOWK	"This door needs a yellow key."

//
//	G_game.C
//
#define GGSAVED	"game saved."

//
//	HU_stuff.C
//
#define HUSTR_MSGU	"[Message unsent]"

#define HUSTR_E1M1	"Outer Prison"
#define HUSTR_E1M2	"Communications Center"
#define HUSTR_E1M3	"Waste Disposal"
#define HUSTR_E1M4	"Supply Depot"
#define HUSTR_E1M5	"Armory"
#define HUSTR_E1M6	"Training Facility"
#define HUSTR_E1M7	"Xenobiotic Materials Lab"
#define HUSTR_E1M8	"Outpost Quarry"
#define HUSTR_E1M9	"Nutrient Recycling"

#define HUSTR_E2M1	"Elemental Gate"
#define HUSTR_E2M2	"Shifter"
#define HUSTR_E2M3	"Reclaimed Facilities"
#define HUSTR_E2M4	"Flooded Installation"
#define HUSTR_E2M5	"Underground Hub"
#define HUSTR_E2M6	"Hidden Sector"
#define HUSTR_E2M7	"Control Complex"
#define HUSTR_E2M8	"Containment Cell"
#define HUSTR_E2M9	"Fortress 31"

#define HUSTR_E3M1	"Land of the Lost"
#define HUSTR_E3M2	"Geothermal Tunnels"
#define HUSTR_E3M3	"Sacrificial Bastion"
#define HUSTR_E3M4	"Oblation Temple"
#define HUSTR_E3M5	"Infernal Hallows"
#define HUSTR_E3M6	"Igneous Intrusion"
#define HUSTR_E3M7	"No Regrets"
#define HUSTR_E3M8	"Ancient Lair"
#define HUSTR_E3M9	"Acquainted With Grief"

#define HUSTR_E4M1	"Maintenance Area"
#define HUSTR_E4M2	"Research Complex"
#define HUSTR_E4M3	"Central Computing"
#define HUSTR_E4M4	"Hydroponic Facility"
#define HUSTR_E4M5	"Engineering Station"
#define HUSTR_E4M6	"Command Center"
#define HUSTR_E4M7	"Waste Treatment"
#define HUSTR_E4M8	"Launch Bay"
#define HUSTR_E4M9	"Operations"

#define HUSTR_1	"Hydroelectric Plant"
#define HUSTR_2	"Filtration Tunnels"
#define HUSTR_3	"Crude Processing Center"
#define HUSTR_4	"Containment Bay"
#define HUSTR_5	"Sludge Burrow"
#define HUSTR_6	"Janus Terminal"
#define HUSTR_7	"Logic Gate"
#define HUSTR_8	"Astronomy Complex"
#define HUSTR_9	"Datacenter"
#define HUSTR_10	"Deadly Outlands"
#define HUSTR_11	"Dimensional Rift Observatory"

#define HUSTR_12	"Railroads"
#define HUSTR_13	"Station Earth"
#define HUSTR_14	"Nuclear Zone"
#define HUSTR_15	"Hostile Takeover"
#define HUSTR_16	"Urban Jungle"
#define HUSTR_17	"City Capitol"
#define HUSTR_18	"Aquatics Lab"
#define HUSTR_19	"Sewage Control"
#define HUSTR_20	"Blood Ember Fortress"

#define HUSTR_21	"Under Realm"
#define HUSTR_22	"Remanasu"
#define HUSTR_23	"Underground Facility"
#define HUSTR_24	"Abandoned Teleporter Lab"
#define HUSTR_25	"Persistence of Memory"
#define HUSTR_26	"Dark Depths"
#define HUSTR_27	"Palace of Red"
#define HUSTR_28	"Grim Redoubt"
#define HUSTR_29	"Melting Point"
#define HUSTR_30	"Jaws of Defeat"

#define HUSTR_31	"Be Quiet"
#define HUSTR_32	"Not Sure"

#define PHUSTR_1	""
#define PHUSTR_2	""
#define PHUSTR_3	""
#define PHUSTR_4	""
#define PHUSTR_5	""
#define PHUSTR_6	""
#define PHUSTR_7	""
#define PHUSTR_8	""
#define PHUSTR_9	""
#define PHUSTR_10	""
#define PHUSTR_11	""

#define PHUSTR_12	""
#define PHUSTR_13	""
#define PHUSTR_14	""
#define PHUSTR_15	""
#define PHUSTR_16	""
#define PHUSTR_17	""
#define PHUSTR_18	""
#define PHUSTR_19	""
#define PHUSTR_20	""

#define PHUSTR_21	""
#define PHUSTR_22	""
#define PHUSTR_23	""
#define PHUSTR_24	""
#define PHUSTR_25	""
#define PHUSTR_26	""
#define PHUSTR_27	""
#define PHUSTR_28	""
#define PHUSTR_29	""
#define PHUSTR_30	""

#define PHUSTR_31	""
#define PHUSTR_32	""

#define THUSTR_1	""
#define THUSTR_2	""
#define THUSTR_3	""
#define THUSTR_4	""
#define THUSTR_5	""
#define THUSTR_6	""
#define THUSTR_7	""
#define THUSTR_8	""
#define THUSTR_9	""
#define THUSTR_10	""
#define THUSTR_11	""

#define THUSTR_12	""
#define THUSTR_13	""
#define THUSTR_14	""
#define THUSTR_15	""
#define THUSTR_16	""
#define THUSTR_17	""
#define THUSTR_18	""
#define THUSTR_19	""
#define THUSTR_20	""

#define THUSTR_21	""
#define THUSTR_22	""
#define THUSTR_23	""
#define THUSTR_24	""
#define THUSTR_25	""
#define THUSTR_26	""
#define THUSTR_27	""
#define THUSTR_28	""
#define THUSTR_29	""
#define THUSTR_30	""

#define THUSTR_31	""
#define THUSTR_32	""

#define HUSTR_CHATMACRO1	""
#define HUSTR_CHATMACRO2	""
#define HUSTR_CHATMACRO3	""
#define HUSTR_CHATMACRO4	""
#define HUSTR_CHATMACRO5	""
#define HUSTR_CHATMACRO6	""
#define HUSTR_CHATMACRO7	""
#define HUSTR_CHATMACRO8	""
#define HUSTR_CHATMACRO9	""
#define HUSTR_CHATMACRO0	""

#define HUSTR_TALKTOSELF1	""
#define HUSTR_TALKTOSELF2	""
#define HUSTR_TALKTOSELF3	""
#define HUSTR_TALKTOSELF4	""
#define HUSTR_TALKTOSELF5	""

#define HUSTR_MESSAGESENT	"[Message Sent]"

// The following should NOT be changed unless it seems
// just AWFULLY necessary

#define HUSTR_PLRGREEN	"Green: "
#define HUSTR_PLRINDIGO	"Indigo: "
#define HUSTR_PLRBROWN	"Brown: "
#define HUSTR_PLRRED		"Red: "

#define HUSTR_KEYGREEN	'g'
#define HUSTR_KEYINDIGO	'i'
#define HUSTR_KEYBROWN	'b'
#define HUSTR_KEYRED	'r'

//
//	AM_map.C
//

#define AMSTR_FOLLOWON	"Map following player."
#define AMSTR_FOLLOWOFF	"Map not following player."

#define AMSTR_GRIDON	"Map grid on."
#define AMSTR_GRIDOFF	"Map grid off."

#define AMSTR_MARKEDSPOT	"Added map bookmark."
#define AMSTR_MARKSCLEARED	"All map bookmarks cleared."

//
//	ST_stuff.C
//

#define STSTR_MUS	"Music changed."
#define STSTR_NOMUS	"Unknown music track?"
#define STSTR_DQDON	"God mode on."
#define STSTR_DQDOFF	"God mode off."

#define STSTR_KFAADDED	"Keys, weapons and ammo added."
#define STSTR_FAADDED	"Weapons and ammo added."

#define STSTR_NCON	"Noclip on."
#define STSTR_NCOFF	"Noclip off."

#define STSTR_BEHOLD	"v, s, i, r, a or l?"
#define STSTR_BEHOLDX	"Power-up Toggled"

#define STSTR_CHOPPERS	"Vroom!"
#define STSTR_CLEV		"Changing Level..."

//
//	F_Finale.C
//
#define E1TEXT	"Free at last from that\ndreadful outpost! But you're\nstill stuck on this rock,\nwith AGM and all their\nmonstrous \"experiments.\"\nBest not to dwell on what\nevil horrors they were\ngoing to create from you...\fYou need a functioning\nstarship to get back to\nEarth. The best chance at\none is the facility they had\nyou in when they first\nbrought you planetside.\nWhen they first gave you\nyour powers.\fWhen the nightmare first\nbegan...\n\nPerfect time for the\nteleporter to glitch out\nyour gear as you get ready\nto raid the Military Labs."
#define E2TEXT	"The massive brutes collapse\nonto the ground, falling\napart bit by bit. The\nstarport is yours.\n\nBut no ship: the launch bay\nsits empty, leaving only a\nmassive teleporter pad.\nLimited inorganics. Fixed\ndestination.\fThe name suggests it's\nprobably the new AGM ship\nhub in this remote star\ncluster. Bastards owe you\nfor what they've done, so\nwhat even is interstellar\npiracy but a bit of D.I.Y. law\nenforcement?\fYou board the platform and\nfade away. Next stop:\nHorizon."
#define E3TEXT	"The abomination explodes\ninto oblivion. What the hell\neven was that?\fAs the shadow sets over\nthis red rock, you realize\nthat you're now trapped\nhere. At least you've got\nmore space in this\nwasteland than your old\ncell.\fYou kick the corpse in\nanger, and it feels good. You\nkick it again, and a remote\nfalls out. You press the\nbutton, and the ground\ngives way to reveal a\nteleporter. You look at the\ngizmo - it says \"To Double\nImpact.\"\fWherever or whatever that\nis, you pray to any listening\ndeity that there's a working\nship on the other side."
#define E4TEXT	"Suppressing fire echoes\nabove as the last survivors\nflee the ship. The launch\nprocess is irreversible:\nkilling you now would only\nbring a slow death drifting\nthrough space.\fFifty-nine. Fifty-eight.\nFifty-seven. . . You melt into\nthe pilot's seat, lost in the\nvoice of an automated\nassembly of angels\ndelivering you from this\nwretched rock.\fThe ship rumbles as she\nwakes up; you think of Earth\nas she lifts off. Hopefully\nAGM won't find you there:\nthey've got the outbreak to\ndeal with, so that'll give\nyou some time.\n\nDestination: Earth!"
// after level 6, put this:

#define C1TEXT	"Not even Earth is safe. The\nmonsters show up ahead of\nyou everywhere you run.\nWhere are they even coming\nfrom?\fDespite all the other\ndestruction they've\nwrought, the teleportation\ninfrastructure remains\nintact - you might be able to\nget back to civilization\nthis way.\fYou find an old pad and boot\nit up. Connection live.\nHandshake established.\n\nGrowling and chittering on\nthe intercom.\n\nPlanted your feet. Checked\nyour weapons. Time to punch\nthrough."
// After level 11, put this:

#define C2TEXT	"You didn't find anyone alive.\nAgain.\n\nThe fighting is taking its\ntoll on you. The pain. The\nbrutality. The loneliness.\nThere's got to be a way to\nsomewhere, something that\nisn't... this.\fA train rumbles in the\ndistance.\n\nYou follow the sound down\nthe empty road and reach\nthe edge of a railyard.\n\nTrains mean cities. Cities\nmean people.\fRight?"
// After level 20, put this:

#define C3TEXT	"Here is no AGM but only\nmonsters. Monsters, no\nhumans and dusty days\nsleeping in old ruins and\neating scraps. No one has\nescaped this wasteland\nalive.\fYou've been tracking their\nmovements. AGM records and\nalien scrawlings point to\nsomething big worming its\nway through the entire\nteleportation network.\nSending its nightmare\narmies of brain-scrambled\nsapients - including humans\n-to conquer all known space.\fAnd now you're fighting at\nits doorstep.\n\nThis could be the beginning\nof your freedom - or your\ndoom."
// After level 29, put this:

#define C4TEXT	"The evil thing becomes\nunstable. Its final roars\necho throughout the room\nuntil it crumples into scrap\nmetal.\n\nA targeting portal opens,\nblissfully unaware of its\nmaster's demise.\fOn the other side you see a\nsmall town. You ditch your\nweapons and slip through,\nleaving AGM and all its\nhorrors behind.\n\nNo one will know who saved\nthem.\fNo one will know what\nhappened here.\n\nNo one will ever find you\nagain."
// Before level 31, put this:

#define C5TEXT	"You step into the\nteleporter. You feel a\nfamiliar flash and... you're\nin a cage? Jailed?\fThere are other cages in\nhere. Occupied. So is this\nhow they capture humans? Or\ndid they set this up\nspecially for you, as a\nreward for being such a\nmonkey wrench in their\nplans?\fThe guards haven't noticed\nyou - yet. Any noise could\nmean death. Or worse.\n\nWhen they zombify you, are\nyou awake the entire time,\nlocked inside of your brain?\n\nYou'd rather not find out."
// Before level 32, put this:

#define C6TEXT	"Forcibly uncaged again.\nGood job.\n\nBut where are you? The air\nand gravity still feel like\nwhatever planet that\nstrange prison had been on.\fYou look around and the\nlayout triggers some old\nmemories from history\nclass.\n\nThis is an arena. Where they\nsend prisoners to die. That\nwasn't an exit - but an\nentrance.\fYou will find your way back\nto the city, but it will have\nto be on the other side of a\nfew homicidal mutants..."
// after map 06	

#define P1TEXT  \
""
// after map 11

#define P2TEXT \
""
// after map 20

#define P3TEXT \
""
// after map 30

#define P4TEXT \
""
// before map 31

#define P5TEXT \
""
// before map 32

#define P6TEXT \
""
#define T1TEXT \
""
#define T2TEXT \
""
#define T3TEXT \
""
#define T4TEXT \
""
#define T5TEXT \
""
#define T6TEXT \
""
//
// Character cast strings F_FINALE.C
//
#define CC_ZOMBIE	"ZOMBIE"
#define CC_SHOTGUN	"SHOTGUN ZOMBIE"
#define CC_HEAVY	"MINIGUN ZOMBIE"
#define CC_IMP	"SERPENTIPEDE"
#define CC_DEMON	"FLESH WORM"
#define CC_LOST	"HATCHLING"
#define CC_CACO	"TRILOBITE"
#define CC_HELL	"PAIN BRINGER"
#define CC_BARON	"PAIN LORD"
#define CC_ARACH	"TECHNOSPIDER"
#define CC_PAIN	"MATRIBITE"
#define CC_REVEN	"OCTAMINATOR"
#define CC_MANCU	"COMBAT SLUG"
#define CC_ARCH	"NECROMANCER"
#define CC_SPIDER	"LARGE TECHNOSPIDER"
#define CC_CYBER	"ASSAULT TRIPOD"
#define CC_HERO	"SAVIOR OF HUMANITY"


#endif

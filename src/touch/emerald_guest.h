// emerald_guest.h — read-only guest facts for the Emerald touch policy.
//
// Addresses come from the pinned pret/pokeemerald build that reproduces the
// USA ROM (sha1 f3ae0881…, variants/emerald/symbols/pokeemerald_emerald_syms.txt);
// struct offsets are from that revision's headers. Thumb function addresses
// are listed with the Thumb bit clear, as they appear in function pointers
// once masked. Everything here READS guest memory; the touch policy steers
// the game only through synthesized key presses.

#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "../emerald_variant.h"

namespace emerald::guest {

namespace addr {
// Core
constexpr std::uint32_t gMain = 0x030022C0;            // callback1 +0, callback2 +4
constexpr std::uint32_t gTasks = 0x03005E00;           // 16 x 0x28
constexpr std::uint32_t gWindows = 0x02020004;         // 32 x 12
constexpr std::uint32_t sTextPrinters = 0x020201B0;    // 32 x 0x24
constexpr std::uint32_t gPaletteFade = 0x02037FD4;
constexpr std::uint32_t gSaveBlock1Ptr = 0x03005D8C;
constexpr std::uint32_t gSaveBlock2Ptr = 0x03005D90;
constexpr std::uint32_t gSprites = 0x02020630;         // 64 x 0x44
constexpr std::uint32_t gSpriteCoordOffsetX = 0x02021BBC;
constexpr std::uint32_t gSpriteCoordOffsetY = 0x02021BBE;
// Menus
constexpr std::uint32_t sMenu = 0x0203CD90;            // menu.o, 12 bytes
constexpr std::uint32_t sYesNoWindowId = 0x0203CD9F;
constexpr std::uint32_t sStartMenuWindowId = 0x0203CD8C;
constexpr std::uint32_t sStartMenuCursorPos = 0x0203760E;
constexpr std::uint32_t sNumStartMenuActions = 0x0203760F;
constexpr std::uint32_t sCurrentStartMenuActions = 0x02037610;
constexpr std::uint32_t sProcessInputDelay = 0x02039F90; // script_menu.o
constexpr std::uint32_t gMenuCallback = 0x03005DF4;      // start_menu.c
// Field
constexpr std::uint32_t gPlayerAvatar = 0x02037590;
constexpr std::uint32_t gObjectEvents = 0x02037350;    // 16 x 0x24
constexpr std::uint32_t gBackupMapLayout = 0x03005DC0; // width, height, map*
constexpr std::uint32_t gMapHeader = 0x02037318;
constexpr std::uint32_t gFieldCamera = 0x03005DD0;
constexpr std::uint32_t sHorizontalCameraPan = 0x03000E28;
constexpr std::uint32_t sVerticalCameraPan = 0x03000E2A;
constexpr std::uint32_t sLockFieldControls = 0x03000F2C;
constexpr std::uint32_t sGlobalScriptContextStatus = 0x03000E38;
constexpr std::uint32_t sGlobalScriptContext = 0x03000E40;
constexpr std::uint32_t sFieldMessageBoxMode = 0x020375BC;
// Battle
constexpr std::uint32_t gBattleTypeFlags = 0x02022FEC;
constexpr std::uint32_t gBattlerControllerFuncs = 0x03005D60; // 4 x ptr
constexpr std::uint32_t gActiveBattler = 0x02024064;
constexpr std::uint32_t gBattlersCount = 0x0202406C;
constexpr std::uint32_t gBattlerPositions = 0x02024076;
constexpr std::uint32_t gActionSelectionCursor = 0x020244AC;  // [4]
constexpr std::uint32_t gMoveSelectionCursor = 0x020244B0;    // [4]
constexpr std::uint32_t gMultiUsePlayerCursor = 0x03005D74;
constexpr std::uint32_t gNumberOfMovesToChoose = 0x03005D78;
constexpr std::uint32_t gBattleMons = 0x02024084;             // 4 x 0x58
constexpr std::uint32_t gBattle_BG0_X = 0x02022E14;
constexpr std::uint32_t gBattle_BG0_Y = 0x02022E16;
constexpr std::uint32_t gMoveNames = EM_ADDR(0x0831977C, 0x08319140);              // 13 bytes each
constexpr std::uint32_t gTypeNames = EM_ADDR(0x0831AE38, 0x0831A7FC);              // 7 bytes each
constexpr std::uint32_t gBattleMoves = EM_ADDR(0x0831C898, 0x0831C298);            // 12 bytes each
// Bag / party
constexpr std::uint32_t gBagPosition = 0x0203CE58;
constexpr std::uint32_t gBagMenu = 0x0203CE54;
constexpr std::uint32_t gPartyMenu = 0x0203CEC8;
constexpr std::uint32_t gPlayerPartyCount = 0x020244E9;
}  // namespace addr

namespace fn {
constexpr std::uint32_t CB1_Overworld = EM_ADDR(0x08085E04, 0x08085E18);
constexpr std::uint32_t CB2_Overworld = EM_ADDR(0x08085E5C, 0x08085E70);
constexpr std::uint32_t CB1_OverworldLink = EM_ADDR(0x08086BD8, 0x08086BEC);
constexpr std::uint32_t CB2_ReturnToField = EM_ADDR(0x080860C8, 0x080860DC);
constexpr std::uint32_t DoCB1_Overworld = EM_ADDR(0x08085DAC, 0x08085DC0);
constexpr std::uint32_t BattleMainCB2 = EM_ADDR(0x08038420, 0x08038424);
constexpr std::uint32_t CB2_InitBattle = EM_ADDR(0x08036760, 0x08036764);
constexpr std::uint32_t CB2_HandleStartBattle = EM_ADDR(0x08036FAC, 0x08036FB0);
constexpr std::uint32_t HandleInputChooseAction = EM_ADDR(0x08057588, 0x0805758C);
constexpr std::uint32_t HandleInputChooseMove = EM_ADDR(0x08057BFC, 0x08057C00);
constexpr std::uint32_t HandleInputChooseTarget = EM_ADDR(0x08057824, 0x08057828);
constexpr std::uint32_t PlayerHandleYesNoInput = EM_ADDR(0x080599D4, 0x080599D8);
constexpr std::uint32_t HandleMoveSwitching = EM_ADDR(0x08058138, 0x0805813C);
constexpr std::uint32_t SafariHandleInputChooseAction = EM_ADDR(0x081593D8, 0x08158F6C);
constexpr std::uint32_t Menu_ProcessInput = EM_ADDR(0x0819856C, 0x08198068);
constexpr std::uint32_t Menu_ProcessInputNoWrap = EM_ADDR(0x081985D8, 0x081980D4);
constexpr std::uint32_t ProcessMenuInput_other = EM_ADDR(0x08198658, 0x08198154);
constexpr std::uint32_t Menu_ProcessInputNoWrapAround_other = EM_ADDR(0x081986C4, 0x081981C0);
constexpr std::uint32_t Menu_ProcessInputNoWrapClearOnChoose = EM_ADDR(0x08198C58, 0x08198754);
constexpr std::uint32_t Menu_ProcessGridInput = EM_ADDR(0x08199334, 0x08198E30);
constexpr std::uint32_t ListMenuDummyTask = EM_ADDR(0x081AE458, 0x081ADF60);
constexpr std::uint32_t ListMenu_ProcessInput = EM_ADDR(0x081AE604, 0x081AE10C);
constexpr std::uint32_t WaitForAorBPress = EM_ADDR(0x0809AC98, 0x0809ACAC);
constexpr std::uint32_t IsFieldMessageBoxHidden = EM_ADDR(0x0809833C, 0x08098350);
constexpr std::uint32_t Task_HandleYesNoInput = EM_ADDR(0x080E215C, 0x080E1DAC);
constexpr std::uint32_t Task_HandleMultichoiceInput = EM_ADDR(0x080E2058, 0x080E1CA8);
constexpr std::uint32_t HandleStartMenuInput = EM_ADDR(0x0809FAC4, 0x0809FAD8);
constexpr std::uint32_t Task_ShowStartMenu = EM_ADDR(0x0809FA34, 0x0809FA48);
constexpr std::uint32_t CB2_BagMenuRun = EM_ADDR(0x081AAD5C, 0x081AA854);
constexpr std::uint32_t Task_BagMenu_HandleInput = EM_ADDR(0x081ABD28, 0x081AB834);
constexpr std::uint32_t CB2_UpdatePartyMenu = EM_ADDR(0x081B01B0, 0x081AFCB8);
constexpr std::uint32_t CB2_MainMenu = EM_ADDR(0x0802F6B0, 0x0802F6B4);
constexpr std::uint32_t Task_HandleMainMenuInput = EM_ADDR(0x0803024C, 0x08030250);
constexpr std::uint32_t CB2_InitTitleScreen = EM_ADDR(0x080AA7A4, 0x080AA7B8);
constexpr std::uint32_t TitleScreenMainCB2 = EM_ADDR(0x080AAB2C, 0x080AAB40);   // title_screen.o MainCB2
constexpr std::uint32_t OptionMenuMainCB2 = EM_ADDR(0x080BA4B0, 0x080BA4C4);    // option_menu.o MainCB2
constexpr std::uint32_t SummaryMainCB2 = EM_ADDR(0x081BFAB4, 0x081BF5BC);       // pokemon_summary_screen.o
constexpr std::uint32_t CB2_PokeStorage = EM_ADDR(0x080C7D54, 0x080C79A8);
constexpr std::uint32_t CB2_Pokedex = EM_ADDR(0x080BB774, 0x080BB79C);
constexpr std::uint32_t CB2_NamingScreen = EM_ADDR(0x080E4F58, 0x080E4BAC);
constexpr std::uint32_t CB2_BuyMenu = EM_ADDR(0x080DFD64, 0x080DF9B4);
constexpr std::uint32_t CB2_TrainerCard = EM_ADDR(0x080C2710, 0x080C24D4);
constexpr std::uint32_t CB2_Pokenav = EM_ADDR(0x081C7400, 0x081C6F08);
constexpr std::uint32_t CB2_EasyChatScreen = EM_ADDR(0x0811A278, 0x08119E88);
constexpr std::uint32_t CB2_ContestMain = EM_ADDR(0x080D823C, 0x080D7E8C);
constexpr std::uint32_t CB2_PlayBlender = EM_ADDR(0x08081898, 0x08081894);
constexpr std::uint32_t CB2_SlotMachine = EM_ADDR(0x0812A670, 0x0812A280);
constexpr std::uint32_t CB2_Roulette = EM_ADDR(0x08140238, 0x0813FE64);
constexpr std::uint32_t CB2_FlyMap = EM_ADDR(0x081248D4, 0x081244E4);
constexpr std::uint32_t CB2_PyramidBag = EM_ADDR(0x081C501C, 0x081C4B24);
constexpr std::uint32_t CB2_FrontierPass = EM_ADDR(0x080C5438, 0x080C508C);
constexpr std::uint32_t CB2_FactorySelect = EM_ADDR(0x0819A4C8, 0x08199FC4);
constexpr std::uint32_t CB2_MailRead = EM_ADDR(0x08121C64, 0x08121874);
}  // namespace fn

// Struct offsets (pokeemerald c2dcc629).
namespace off {
constexpr std::uint32_t kTaskSize = 0x28, kTaskFunc = 0, kTaskActive = 4, kTaskData = 8;
constexpr std::uint32_t kWindowSize = 12;   // bg, left, top, width, height, pal, base(u16), data*
constexpr std::uint32_t kTextPrinterSize = 0x24, kTextPrinterActive = 0x1B, kTextPrinterState = 0x1C;
constexpr std::uint32_t kTextPrinterWindow = 0x04;  // printerTemplate.windowId
// ListMenu inside Task data (task + 8).
constexpr std::uint32_t kListItems = 0x08, kListTotal = 0x14, kListMaxShowed = 0x16,
                        kListWindow = 0x18, kListItemX = 0x1A, kListCursorX = 0x1B,
                        kListUpTextY = 0x1C, kListPadding = 0x1E, kListFont = 0x1F,
                        kListScroll = 0x20, kListSelected = 0x22;
constexpr std::uint32_t kObjectEventSize = 0x24;
}  // namespace off

// Maximum glyph height per font id (text.c sFontInfos).
inline int font_height(unsigned font_id) {
    static const std::uint8_t heights[] = {12, 16, 14, 14, 14, 14, 16, 16, 8};
    return font_id < sizeof(heights) ? heights[font_id] : 16;
}

// Decode a Gen III string (charmap.txt subset used by names) into UTF-8.
std::string decode_text(const std::uint8_t* src, std::size_t max_len);

// Side-effect-free reads over the bus's backing stores.
struct Mem {
    const std::uint8_t* ewram = nullptr;
    const std::uint8_t* iwram = nullptr;
    const std::uint8_t* rom = nullptr;
    std::size_t rom_size = 0;
    const std::uint8_t* vram = nullptr;
    const std::uint8_t* io = nullptr;
    const std::uint8_t* oam = nullptr;
    const std::uint8_t* pal = nullptr;

    static Mem current();
    bool ok() const { return ewram && iwram && rom && io; }

    const std::uint8_t* ptr(std::uint32_t a, std::size_t n) const {
        if (a >= 0x02000000u && a + n <= 0x02040000u && ewram) return ewram + (a - 0x02000000u);
        if (a >= 0x03000000u && a + n <= 0x03008000u && iwram) return iwram + (a - 0x03000000u);
        if (a >= 0x08000000u && rom && a - 0x08000000u + n <= rom_size) return rom + (a - 0x08000000u);
        if (a >= 0x06000000u && a + n <= 0x06018000u && vram) return vram + (a - 0x06000000u);
        return nullptr;
    }
    std::uint8_t u8(std::uint32_t a) const { auto* p = ptr(a, 1); return p ? p[0] : 0; }
    std::int8_t s8(std::uint32_t a) const { return static_cast<std::int8_t>(u8(a)); }
    std::uint16_t u16(std::uint32_t a) const {
        auto* p = ptr(a, 2);
        return p ? static_cast<std::uint16_t>(p[0] | (p[1] << 8)) : 0;
    }
    std::int16_t s16(std::uint32_t a) const { return static_cast<std::int16_t>(u16(a)); }
    std::uint32_t u32(std::uint32_t a) const {
        auto* p = ptr(a, 4);
        return p ? (std::uint32_t(p[0]) | (std::uint32_t(p[1]) << 8) |
                    (std::uint32_t(p[2]) << 16) | (std::uint32_t(p[3]) << 24)) : 0;
    }
    std::uint16_t io16(std::uint32_t off) const {
        return io ? static_cast<std::uint16_t>(io[off] | (io[off + 1] << 8)) : 0;
    }
    // Function pointer with the Thumb bit cleared.
    std::uint32_t func(std::uint32_t a) const { return u32(a) & ~1u; }
};

}  // namespace emerald::guest

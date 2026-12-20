#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <memory>
#include <string>
#include <vector>
using std::max;
using std::min;
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <objidl.h>
#include <gdiplus.h>

namespace config {
constexpr int spriteW = 52;
constexpr int spriteH = 42;
constexpr int padX = 2;
constexpr int padTop = 16;
constexpr double walkSpeed = 45;
constexpr double runSpeed = 210;
constexpr double gravity = 1800;
constexpr double snapDistance = 40;
constexpr double up = -1;
}

struct Color { char symbol; uint32_t rgb; };
struct Palette { const Color* colors; int count; };
struct Layer { int x, y, w, h; const char* pixels; };
struct Frame { const Layer* body; int headX; };
struct Animation { const Frame* frames; int count; };
enum class Anim { sit, blink, happy, crouch, air, airHappy, sleep, held, count };
struct Breed { const wchar_t* name; Palette palette; const Animation* animations; };

static const Layer jinnySit0 = {3, 2, 39, 40,
    "....................kk................."
    "...................kggk................"
    "..................kggggk..............."
    "..................kgggggk.........kkk.."
    ".................kgggiggk........kqqqk."
    ".................kggiigggk......kqqqqk."
    ".................kggiiiggk.....kqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk...kqqqqqqqk."
    ".................kggiiiggk...kqqqqqqk.."
    "..................kggiigkkkkkkqqqqqqk.."
    "..................kggkkkqqqqqkkkqqqk..."
    "...................kkqqqqqqqqqqqkkk...."
    "..................kqqqggggqqqqqqqqk...."
    ".................kqqggggggqqqqqqqqqk..."
    "................kqgggggggggqqqqqqggqk.."
    "................kgggggggggggqqqqggggk.."
    "...............kgggbbbgggggggggbbbgggk."
    "............kkkkggbhhbbgggggggbhhbbggk."
    "..........kkgggkggbhhbbgggggggbhhbbggk."
    "........kkgggggkggbbbbbgggggggbbbbbggk."
    ".......kggggggkgggbbbhbgggggggbbbhbgggk"
    "......kgggggggkggggbbbggwpppwggbbbggggk"
    "......kgggggggqkcccggggwwwpwwwggggccck."
    ".....kgggggggggkggggggwwwwmwwwwggggggk."
    "....kggggggggggqkkggggwwwmwmwwwggggkk.."
    "....kggggggggggqqqkggggwwwwwwwggggk...."
    "....kggggggggggqqqqkkkggwwwwwggkkk....."
    "..kkkggggggggggqqqqqqqkkkkkkkkk........"
    ".kwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqwwwqqqqk........"
    "kwwwwkgggggggggqqqqqqwwwwwwwqqk........"
    "kwwwwwkgggggggqqqqqqwwwwwwwwwqk........"
    ".kwwwwkggkkkkgqqqqqkkkkwwwkkkwk........"
    "..kkkkkkkwwwwkqqqqkqqqqkwkqqqk........."
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    "........kkkkkkkkkkkkkkkkkkkkkk........."};

static const Layer jinnySit1 = {3, 2, 39, 40,
    "....................kk................."
    "...................kggk................"
    "..................kggggk..............."
    "..................kgggggk.........kkk.."
    ".................kgggiggk........kqqqk."
    ".................kggiigggk......kqqqqk."
    ".................kggiiiggk.....kqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk...kqqqqqqqk."
    ".................kggiiiggk...kqqqqqqk.."
    "..................kggiigkkkkkkqqqqqqk.."
    "..................kggkkkqqqqqkkkqqqk..."
    "...................kkqqqqqqqqqqqkkk...."
    "..................kqqqggggqqqqqqqqk...."
    ".................kqqggggggqqqqqqqqqk..."
    "................kqgggggggggqqqqqqggqk.."
    "................kgggggggggggqqqqggggk.."
    ".............kkkgggbbbgggggggggbbbgggk."
    "..........kkkggkggbhhbbgggggggbhhbbggk."
    ".........kgggggkggbhhbbgggggggbhhbbggk."
    "........kggggggkggbbbbbgggggggbbbbbggk."
    ".......kggggggkgggbbbhbgggggggbbbhbgggk"
    "......kgggggggkggggbbbggwpppwggbbbggggk"
    ".....kggggggggqkcccggggwwwpwwwggggccck."
    ".....kgggggggggkggggggwwwwmwwwwggggggk."
    "....kggggggggggqkkggggwwwmwmwwwggggkk.."
    "....kggggggggggqqqkggggwwwwwwwggggk...."
    "....kggggggggggqqqqkkkggwwwwwggkkk....."
    "..kkkggggggggggqqqqqqqkkkkkkkkk........"
    ".kwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwwkgggggggggqqqqqqqqwwwqqqqk........"
    "kwwwwkgggggggggqqqqqqwwwwwwwqqk........"
    "kwwwwwkgggggggqqqqqqwwwwwwwwwqk........"
    ".kwwwwkggkkkkgqqqqqkkkkwwwkkkwk........"
    "..kkkkkkkwwwwkqqqqkqqqqkwkqqqk........."
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    "........kkkkkkkkkkkkkkkkkkkkkk........."};

static const Layer jinnyBlink0 = {3, 2, 39, 40,
    "....................kk................."
    "...................kggk................"
    "..................kggggk..............."
    "..................kgggggk.........kkk.."
    ".................kgggiggk........kqqqk."
    ".................kggiigggk......kqqqqk."
    ".................kggiiiggk.....kqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk...kqqqqqqqk."
    ".................kggiiiggk...kqqqqqqk.."
    "..................kggiigkkkkkkqqqqqqk.."
    "..................kggkkkqqqqqkkkqqqk..."
    "...................kkqqqqqqqqqqqkkk...."
    "..................kqqqggggqqqqqqqqk...."
    ".................kqqggggggqqqqqqqqqk..."
    "................kqgggggggggqqqqqqggqk.."
    "................kgggggggggggqqqqggggk.."
    "...............kgggggggggggggggggggggk."
    "............kkkkgggggggggggggggggggggk."
    "..........kkgggkggbgggbgggggggbgggbggk."
    "........kkgggggkgggbbbgggggggggbbbgggk."
    ".......kggggggkgggggggggggggggggggggggk"
    "......kgggggggkgggggggggwpppwgggggggggk"
    "......kgggggggqkcccggggwwwpwwwggggccck."
    ".....kgggggggggkggggggwwwwmwwwwggggggk."
    "....kggggggggggqkkggggwwwmwmwwwggggkk.."
    "....kggggggggggqqqkggggwwwwwwwggggk...."
    "....kggggggggggqqqqkkkggwwwwwggkkk....."
    "..kkkggggggggggqqqqqqqkkkkkkkkk........"
    ".kwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqwwwqqqqk........"
    "kwwwwkgggggggggqqqqqqwwwwwwwqqk........"
    "kwwwwwkgggggggqqqqqqwwwwwwwwwqk........"
    ".kwwwwkggkkkkgqqqqqkkkkwwwkkkwk........"
    "..kkkkkkkwwwwkqqqqkqqqqkwkqqqk........."
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    "........kkkkkkkkkkkkkkkkkkkkkk........."};

static const Layer jinnyHappy0 = {3, 2, 39, 40,
    "....................kk................."
    "...................kggk................"
    "..................kggggk..............."
    "..................kgggggk.........kkk.."
    ".................kgggiggk........kqqqk."
    ".................kggiigggk......kqqqqk."
    ".................kggiiiggk.....kqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk...kqqqqqqqk."
    ".................kggiiiggk...kqqqqqqk.."
    "..................kggiigkkkkkkqqqqqqk.."
    "..................kggkkkqqqqqkkkqqqk..."
    "...................kkqqqqqqqqqqqkkk...."
    "..................kqqqggggqqqqqqqqk...."
    ".................kqqggggggqqqqqqqqqk..."
    "................kqgggggggggqqqqqqggqk.."
    "................kgggggggggggqqqqggggk.."
    "...............kgggggggggggggggggggggk."
    "............kkkkgggggggggggggggggggggk."
    "..........kkgggkgggggggggggggggggggggk."
    "........kkgggggkgggbbbgggggggggbbbgggk."
    ".......kggggggkgggbgggbgggggggbgggbgggk"
    "......kgggggggkgggggggggwpppwgggggggggk"
    "......kgggggggqkcccggggwwwpwwwggggccck."
    ".....kgggggggggkggggggwwwwmwwwwggggggk."
    "....kggggggggggqkkggggwwwmwmwwwggggkk.."
    "....kggggggggggqqqkggggwwwwwwwggggk...."
    "....kggggggggggqqqqkkkggwwwwwggkkk....."
    "..kkkggggggggggqqqqqqqkkkkkkkkk........"
    ".kwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqwwwqqqqk........"
    "kwwwwkgggggggggqqqqqqwwwwwwwqqk........"
    "kwwwwwkgggggggqqqqqqwwwwwwwwwqk........"
    ".kwwwwkggkkkkgqqqqqkkkkwwwkkkwk........"
    "..kkkkkkkwwwwkqqqqkqqqqkwkqqqk........."
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    "........kkkkkkkkkkkkkkkkkkkkkk........."};

static const Layer jinnyHappy1 = {3, 2, 39, 40,
    "....................kk................."
    "...................kggk................"
    "..................kggggk..............."
    "..................kgggggk.........kkk.."
    ".................kgggiggk........kqqqk."
    ".................kggiigggk......kqqqqk."
    ".................kggiiiggk.....kqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk....kqqqqqqk."
    ".................kggiiiggk...kqqqqqqqk."
    ".................kggiiiggk...kqqqqqqk.."
    "..................kggiigkkkkkkqqqqqqk.."
    "..................kggkkkqqqqqkkkqqqk..."
    "...................kkqqqqqqqqqqqkkk...."
    "..................kqqqggggqqqqqqqqk...."
    ".................kqqggggggqqqqqqqqqk..."
    "................kqgggggggggqqqqqqggqk.."
    "................kgggggggggggqqqqggggk.."
    ".............kkkgggggggggggggggggggggk."
    "..........kkkggkgggggggggggggggggggggk."
    ".........kgggggkgggggggggggggggggggggk."
    "........kggggggkgggbbbgggggggggbbbgggk."
    ".......kggggggkgggbgggbgggggggbgggbgggk"
    "......kgggggggkgggggggggwpppwgggggggggk"
    ".....kggggggggqkcccggggwwwpwwwggggccck."
    ".....kgggggggggkggggggwwwwmwwwwggggggk."
    "....kggggggggggqkkggggwwwmwmwwwggggkk.."
    "....kggggggggggqqqkggggwwwwwwwggggk...."
    "....kggggggggggqqqqkkkggwwwwwggkkk....."
    "..kkkggggggggggqqqqqqqkkkkkkkkk........"
    ".kwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwkggggggggggqqqqqqqqqqqqqqqk........"
    "kwwwwkgggggggggqqqqqqqqwwwqqqqk........"
    "kwwwwkgggggggggqqqqqqwwwwwwwqqk........"
    "kwwwwwkgggggggqqqqqqwwwwwwwwwqk........"
    ".kwwwwkggkkkkgqqqqqkkkkwwwkkkwk........"
    "..kkkkkkkwwwwkqqqqkqqqqkwkqqqk........."
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    ".......kwwwwwwkqqkqqqqqqkqqqqqk........"
    "........kkkkkkkkkkkkkkkkkkkkkk........."};

static const Layer jinnyCrouch0 = {2, 6, 42, 36,
    ".......................kk................."
    "......................kggk................"
    ".....................kggggk..............."
    ".....................kgggggk.........kkk.."
    "....................kgggiggk........kqqqk."
    "....................kggiigggk......kqqqqk."
    "....................kggiiiggk.....kqqqqqk."
    "....................kggiiiggk....kqqqqqqk."
    "....................kggiiiggk....kqqqqqqk."
    "....................kggiiiggk...kqqqqqqqk."
    "....................kggiiiggk...kqqqqqqk.."
    ".....................kggiigkkkkkkqqqqqqk.."
    ".....................kggkkkqqqqqkkkqqqk..."
    "......................kkqqqqqqqqqqqkkk...."
    ".....................kqqqggggqqqqqqqqk...."
    "....................kqqggggggqqqqqqqqqk..."
    "...................kqgggggggggqqqqqqggqk.."
    "...................kgggggggggggqqqqggggk.."
    "..................kgggbbbgggggggggbbbgggk."
    "...........kkkkkkkkggbhhbbgggggggbhhbbggk."
    ".........kkgggggggkggbhhbbgggggggbhhbbggk."
    ".......kkgggggggggkggbbbbbgggggggbbbbbggk."
    "......kggggggggqqkgggbbbhbgggggggbbbhbgggk"
    ".....kggggggggqqqkggggbbbggwpppwggbbbggggk"
    "....kgggggggggqqqqkcccggggwwwpwwwggggccck."
    "....kggggggggggqqqkggggggwwwwmwwwwggggggk."
    "..kkgggggggggggqqqqkkggggwwwmwmwwwggggkk.."
    ".kwkgggggggggggqqqqqqkggggwwwwwwwggggk...."
    "kwwkggggggggggqqqqqqqqkkkggwwwwwggkkk....."
    "kwwwkgggggggggqqqqqqqqqqqkkkkkkkkk........"
    "kwwwkgggggggggqqqqqqqqqqwwwwwwwqk........."
    "kwwwwkgggkkkkkqqqqqqqqqwwwwkkkkwk........."
    ".kwwwwkgkwwwwwkqqqqqqqwwwwkqqqqk.........."
    "..kkkk.kwwwwwwwkqqqqqqqwwkqqqqqqk........."
    ".......kwwwwwwwkqqqqkkkqwkqqqqqqk........."
    "........kkkkkkkkkkkk...kkkkkkkkk.........."};

static const Layer jinnyAir0 = {2, 5, 42, 33,
    "...................kkkk..................."
    ".................kkqqqqkkk................"
    "...............kkkkkkqqqqqkk.............."
    "..............kggggggkkqqqqqk............."
    ".............kgggggggggkkqqqqk............"
    ".............kgggggggggggkqkkkkk.........."
    "..............kgggggggggkkkqqqqqkkk......."
    "...............kggggggkkqqqqqqqqqqqkk....."
    "................kkgggkqqqggggqqqqqqqqk...."
    "..................kkkqqggggggqqqqqqqqqk..."
    "...................kqgggggggggqqqqqqggqk.."
    "...................kgggggggggggqqqqggggk.."
    "..................kgggbbbgggggggggbbbgggk."
    "..................kggbhhbbgggggggbhhbbggk."
    "..................kggbhhbbgggggggbhhbbggk."
    "............kkkkkkkggbbbbbgggggggbbbbbggk."
    ".........kkkgggggkgggbbbhbgggggggbbbhbgggk"
    "...kkk..kggggggggkggggbbbggwpppwggbbbggggk"
    "..kwwwkkgggggggqqqkcccggggwwwpwwwggggccck."
    ".kwwwwkgggggggqqqqkggggggwwwwmwwwwggggggk."
    "kwwwwkgggggggggqqqqkkggggwwwmwmwwwggggkk.."
    "kwwwkggggggggggqqqqqqkggggwwwwwwwggggk...."
    "kwwwkggggggggggqqqqqqqkkkggwwwwwggkkk....."
    ".kwwkggggggggggqqqqqqqqqqkkkkkkkkk........"
    "..kwkggggggggggqqqqqqqqwwwwwqqqkkk........"
    "...kkkggggggggqqqqqqqwkkkkkwwwkqqqk......."
    ".....kkgggggggqqqqqqwkqqqqqkwkqqqqqk......"
    "....kwwkggggggqqqqqqqkqqqqqqkqqqqqqk......"
    "...kwwwwkggggqqqqqqqqqkqqqqqqkkqqqk......."
    "..kwwwwwwkkkqqqqqqqkkk.kqqqqqk.kkk........"
    "..kwwwwwwk..kkkkkkk.....kkkkk............."
    "..kwwwwkk................................."
    "...kkkk..................................."};

static const Layer jinnyAirHappy0 = {2, 5, 42, 33,
    "...................kkkk..................."
    ".................kkqqqqkkk................"
    "...............kkkkkkqqqqqkk.............."
    "..............kggggggkkqqqqqk............."
    ".............kgggggggggkkqqqqk............"
    ".............kgggggggggggkqkkkkk.........."
    "..............kgggggggggkkkqqqqqkkk......."
    "...............kggggggkkqqqqqqqqqqqkk....."
    "................kkgggkqqqggggqqqqqqqqk...."
    "..................kkkqqggggggqqqqqqqqqk..."
    "...................kqgggggggggqqqqqqggqk.."
    "...................kgggggggggggqqqqggggk.."
    "..................kgggggggggggggggggggggk."
    "..................kgggggggggggggggggggggk."
    "..................kgggggggggggggggggggggk."
    "............kkkkkkkgggbbbgggggggggbbbgggk."
    ".........kkkgggggkgggbgggbgggggggbgggbgggk"
    "...kkk..kggggggggkgggggggggwpppwgggggggggk"
    "..kwwwkkgggggggqqqkcccggggwwwpwwwggggccck."
    ".kwwwwkgggggggqqqqkggggggwwwwmwwwwggggggk."
    "kwwwwkgggggggggqqqqkkggggwwwmwmwwwggggkk.."
    "kwwwkggggggggggqqqqqqkggggwwwwwwwggggk...."
    "kwwwkggggggggggqqqqqqqkkkggwwwwwggkkk....."
    ".kwwkggggggggggqqqqqqqqqqkkkkkkkkk........"
    "..kwkggggggggggqqqqqqqqwwwwwqqqkkk........"
    "...kkkggggggggqqqqqqqwkkkkkwwwkqqqk......."
    ".....kkgggggggqqqqqqwkqqqqqkwkqqqqqk......"
    "....kwwkggggggqqqqqqqkqqqqqqkqqqqqqk......"
    "...kwwwwkggggqqqqqqqqqkqqqqqqkkqqqk......."
    "..kwwwwwwkkkqqqqqqqkkk.kqqqqqk.kkk........"
    "..kwwwwwwk..kkkkkkk.....kkkkk............."
    "..kwwwwkk................................."
    "...kkkk..................................."};

static const Layer jinnySleep0 = {1, 18, 42, 24,
    "...................kkkk..................."
    ".................kkqqqqkkk................"
    "...............kkkkkkqqqqqkk.............."
    "..............kggggggkkqqqqqk............."
    ".............kgggggggggkkqqqqk............"
    ".............kgggggggggggkqkkkkk.........."
    "..............kgggggggggkkkqqqqqkkk......."
    "...............kggggggkkqqqqqqqqqqqkk....."
    "................kkgggkqqqggggqqqqqqqqk...."
    ".............kkkkkkkkqqggggggqqqqqqqqqk..."
    "..........kkkggggggkqgggggggggqqqqqqggqk.."
    "........kkgggggggggkgggggggggggqqqqggggk.."
    ".......kgggggggqqqkgggggggggggggggggggggk."
    "......kgggggggggqqkgggggggggggggggggggggk."
    "....kkggggggggggqqkggbgggbgggggggbgggbggk."
    "..kkkgggggggggggqqkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggqkgggggggggggggggggggggggk"
    "kwwwkgggggggggggqkgggggggggwpppwgggggggggk"
    "kwwwkgggggggggggqqkcccggggwwwpwwwggggccck."
    "kwwwwkggggggkkkkqqkggggggwwwwmwwwwggggggk."
    ".kwwwwkggggkwwwwkqqkkggggwwwmwmwwwggggkk.."
    "..kkwwkkggkwwwwwwkqqqkggggwwwwwwwggggk...."
    "....kk..kkkwwwwwwkqqqqkkkggwwwwwggkkk....."
    "..........kkkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer jinnySleep1 = {1, 18, 42, 24,
    "...................kkkk..................."
    ".................kkqqqqkkk................"
    "...............kkkkkkqqqqqkk.............."
    "..............kggggggkkqqqqqk............."
    ".............kgggggggggkkqqqqk............"
    ".............kgggggggggggkqkkkkk.........."
    "..............kgggggggggkkkqqqqqkkk......."
    "...............kggggggkkqqqqqqqqqqqkk....."
    ".............kkkkkgggkqqqggggqqqqqqqqk...."
    "..........kkkgggggkkkqqggggggqqqqqqqqqk..."
    "........kkgggggggggkqgggggggggqqqqqqggqk.."
    ".......kgggggggggggkgggggggggggqqqqggggk.."
    "......kggggggggqqqkgggggggggggggggggggggk."
    ".....kggggggggggqqkgggggggggggggggggggggk."
    "....kgggggggggggqqkggbgggbgggggggbgggbggk."
    "..kkkgggggggggggqqkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggqkgggggggggggggggggggggggk"
    "kwwwkgggggggggggqkgggggggggwpppwgggggggggk"
    "kwwwkgggggggggggqqkcccggggwwwpwwwggggccck."
    "kwwwwkggggggkkkkqqkggggggwwwwmwwwwggggggk."
    ".kwwwwkggggkwwwwkqqkkggggwwwmwmwwwggggkk.."
    "..kkwwkkggkwwwwwwkqqqkggggwwwwwwwggggk...."
    "....kk..kkkwwwwwwkqqqqkkkggwwwwwggkkk....."
    "..........kkkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer snowSit0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkgggggkkkgk....."
    ".................kkgggggggggggkk....."
    "................kgggggggggggggggk...."
    "...............kgggggggggggggggggk..."
    "..............kgggggggggggggggggggk.."
    "..............kgggggggggggggggggggk.."
    ".............kgggbbbgggggggggbbbgggk."
    ".............kggbhhbbgggggggbhhbbggk."
    ".............kggbhhbbgggggggbhhbbggk."
    "............kkggbbbbbgggggggbbbbbggk."
    ".........kkkkgggbbbhbgggggggbbbhbgggk"
    "........kgggkggggbbbgwwpppwwgbbbggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwkggggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    "..kwwwkggggkkkkggggkkkgggkkkk........"
    "...kkkkkggkwwwwkggkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer snowSit1 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkgggggkkkgk....."
    ".................kkgggggggggggkk....."
    "................kgggggggggggggggk...."
    "...............kgggggggggggggggggk..."
    "..............kgggggggggggggggggggk.."
    "..............kgggggggggggggggggggk.."
    ".............kgggbbbgggggggggbbbgggk."
    ".............kggbhhbbgggggggbhhbbggk."
    ".............kggbhhbbgggggggbhhbbggk."
    "..........kkkkggbbbbbgggggggbbbbbggk."
    "........kkggkgggbbbhbgggggggbbbhbgggk"
    ".......kggggkggggbbbgwwpppwwgbbbggggk"
    "......kggggggkcccggggwwwpwwwggggccck."
    ".....kgggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    "..kwwwkggggkkkkggggkkkgggkkkk........"
    "...kkkkkggkwwwwkggkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer snowBlink0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkgggggkkkgk....."
    ".................kkgggggggggggkk....."
    "................kgggggggggggggggk...."
    "...............kgggggggggggggggggk..."
    "..............kgggggggggggggggggggk.."
    "..............kgggggggggggggggggggk.."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    ".............kggbgggbgggggggbgggbggk."
    "............kkgggbbbgggggggggbbbgggk."
    ".........kkkkgggggggggggggggggggggggk"
    "........kgggkggggggggwwpppwwggggggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwkggggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    "..kwwwkggggkkkkggggkkkgggkkkk........"
    "...kkkkkggkwwwwkggkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer snowHappy0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkgggggkkkgk....."
    ".................kkgggggggggggkk....."
    "................kgggggggggggggggk...."
    "...............kgggggggggggggggggk..."
    "..............kgggggggggggggggggggk.."
    "..............kgggggggggggggggggggk.."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    "............kkgggbbbgggggggggbbbgggk."
    ".........kkkkgggbgggbgggggggbgggbgggk"
    "........kgggkggggggggwwpppwwggggggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwkggggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    "..kwwwkggggkkkkggggkkkgggkkkk........"
    "...kkkkkggkwwwwkggkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer snowHappy1 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkgggggkkkgk....."
    ".................kkgggggggggggkk....."
    "................kgggggggggggggggk...."
    "...............kgggggggggggggggggk..."
    "..............kgggggggggggggggggggk.."
    "..............kgggggggggggggggggggk.."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    "..........kkkkgggbbbgggggggggbbbgggk."
    "........kkggkgggbgggbgggggggbgggbgggk"
    ".......kggggkggggggggwwpppwwggggggggk"
    "......kggggggkcccggggwwwpwwwggggccck."
    ".....kgggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    ".kwwwkgggggggggggggggggggggggk......."
    "..kwwwkggggkkkkggggkkkgggkkkk........"
    "...kkkkkggkwwwwkggkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer snowCrouch0 = {3, 7, 40, 35,
    "....................kkk.........kkk....."
    "...................kgggk.......kgggk...."
    "..................kgggggk.....kgggggk..."
    "..................kggggggk...kggggggk..."
    "..................kggppggk...kggppggk..."
    "..................kggppggk...kggppggk..."
    "..................kggpppgk...kggpppgk..."
    "..................kggpppggk.kggpppggk..."
    "..................kggpppggk.kggpppggk..."
    "..................kggpppggk.kggpppggk..."
    "...................kggppggk.kggpppgk...."
    "...................kggppgkkkkkgppggk...."
    "....................kgkkkgggggkkkgk....."
    "....................kkgggggggggggkk....."
    "...................kgggggggggggggggk...."
    "..................kgggggggggggggggggk..."
    ".................kgggggggggggggggggggk.."
    ".................kgggggggggggggggggggk.."
    "................kgggbbbgggggggggbbbgggk."
    "................kggbhhbbgggggggbhhbbggk."
    "...........kkkkkkggbhhbbgggggggbhhbbggk."
    ".........kkgggggkggbbbbbgggggggbbbbbggk."
    ".......kkggggggkgggbbbhbgggggggbbbhbgggk"
    "......kggggggggkggggbbbgwwpppwwgbbbggggk"
    "...kkkggggggggggkcccggggwwwpwwwggggccck."
    "..kwkgggggggggggkccgggggwwmwmwwgggggcck."
    ".kwwkggggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwkggggggggggggggkggggggwwwggggggk...."
    "kwwwkgggggggggggggggkkkgggggggggkkk....."
    "kwwwkggggggggggggggggggkkkkkkkkk........"
    ".kwwwkggggkkkkkgggggggggggkkkggk........"
    "..kwwwkggkwwwwwkgggggggggkwwwkk........."
    "...kkk.kkwwwwwwwkgggggggkwwwwwk........."
    "........kwwwwwwwkgggkkggkwwwwwk........."
    ".........kkkkkkkkkkk..kkkkkkkk.........."};

static const Layer snowAir0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkgggggkkk......."
    "..............kggggggkkgggggggggggkk....."
    "...............kkgggkgggggggggggggggk...."
    ".................kkkgggggggggggggggggk..."
    "..................kgggggggggggggggggggk.."
    "..................kgggggggggggggggggggk.."
    ".................kgggbbbgggggggggbbbgggk."
    ".................kggbhhbbgggggggbhhbbggk."
    ".................kggbhhbbgggggggbhhbbggk."
    ".................kggbbbbbgggggggbbbbbggk."
    "............kkkkkgggbbbhbgggggggbbbhbgggk"
    "...kkkk...kkggggkggggbbbgwwpppwwgbbbggggk"
    "..kwwwwkkkgggggggkcccggggwwwpwwwggggccck."
    ".kwwwwwkgggggggggkccgggggwwmwmwwgggggcck."
    ".kwwwwkgggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwwwkgggggggggggggkggggggwwwggggggk...."
    ".kwwwkgggggggggggggggkkkgggggggggkkk....."
    ".kwwwkggggggggggggggggggkkkkkkkkk........"
    "..kwwkggggggggggggggggkkkggggkkk........."
    "...kkkgggggggggggggggkwwwkkgkwwwk........"
    ".....kggggggggggggggkwwwwwwkwwwwwk......."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk......."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk........"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer snowAirHappy0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkgggggkkk......."
    "..............kggggggkkgggggggggggkk....."
    "...............kkgggkgggggggggggggggk...."
    ".................kkkgggggggggggggggggk..."
    "..................kgggggggggggggggggggk.."
    "..................kgggggggggggggggggggk.."
    ".................kgggggggggggggggggggggk."
    ".................kgggggggggggggggggggggk."
    ".................kgggggggggggggggggggggk."
    ".................kgggbbbgggggggggbbbgggk."
    "............kkkkkgggbgggbgggggggbgggbgggk"
    "...kkkk...kkggggkggggggggwwpppwwggggggggk"
    "..kwwwwkkkgggggggkcccggggwwwpwwwggggccck."
    ".kwwwwwkgggggggggkccgggggwwmwmwwgggggcck."
    ".kwwwwkgggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwwwkgggggggggggggkggggggwwwggggggk...."
    ".kwwwkgggggggggggggggkkkgggggggggkkk....."
    ".kwwwkggggggggggggggggggkkkkkkkkk........"
    "..kwwkggggggggggggggggkkkggggkkk........."
    "...kkkgggggggggggggggkwwwkkgkwwwk........"
    ".....kggggggggggggggkwwwwwwkwwwwwk......."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk......."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk........"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer snowSleep0 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkgggggkkk......."
    "..............kggggggkkgggggggggggkk....."
    "...............kkgggkgggggggggggggggk...."
    ".................kkkgggggggggggggggggk..."
    "..............kkkkkgggggggggggggggggggk.."
    "..........kkkkggggkgggggggggggggggggggk.."
    "........kkgggggggkgggggggggggggggggggggk."
    "......kkgggggggggkgggggggggggggggggggggk."
    "...kkkgggggggggggkggbgggbgggggggbgggbggk."
    "..kwwkgggggggggggkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggkgggggggggggggggggggggggk"
    ".kwwkgggggggggggkggggggggwwpppwwggggggggk"
    "kwwwkggggggggggggkcccggggwwwpwwwggggccck."
    ".kwwwkggggggkkkkgkccgggggwwmwmwwgggggcck."
    ".kwwwkgggggkwwwwkgkkgggggwwwwwwwgggggkk.."
    "..kwwwkkggkwwwwwwkggkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkgggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer snowSleep1 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkgggggkkk......."
    "..............kggggggkkgggggggggggkk....."
    "...............kkgggkgggggggggggggggk...."
    "..............kkkkkkgggggggggggggggggk..."
    "..........kkkkggggkgggggggggggggggggggk.."
    "........kkggggggggkgggggggggggggggggggk.."
    ".......kgggggggggkgggggggggggggggggggggk."
    "......kggggggggggkgggggggggggggggggggggk."
    "...kkkgggggggggggkggbgggbgggggggbgggbggk."
    "..kwkggggggggggggkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggkgggggggggggggggggggggggk"
    ".kwwkgggggggggggkggggggggwwpppwwggggggggk"
    "kwwwkggggggggggggkcccggggwwwpwwwggggccck."
    ".kwwwkggggggkkkkgkccgggggwwmwmwwgggggcck."
    ".kwwwwkggggkwwwwkgkkgggggwwwwwwwgggggkk.."
    "..kwwwwkggkwwwwwwkggkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkgggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer cocoaSit0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkqqqqqkkkgk....."
    ".................kkgggqqqqqgggkk....."
    "................kggggqqqqqqqggggk...."
    "...............kggggggqqqqqggggggk..."
    "..............kgggggggqqqqqgggggggk.."
    "..............kggggggggqqqggggggggk.."
    ".............kgggbbbgggggggggbbbgggk."
    ".............kggbhhbbgggggggbhhbbggk."
    ".............kggbhhbbgggggggbhhbbggk."
    "............kkggbbbbbgggggggbbbbbggk."
    ".........kkkkgggbbbhbgggggggbbbhbgggk"
    "........kgggkggggbbbgwwpppwwgbbbggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwkggggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer cocoaSit1 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkqqqqqkkkgk....."
    ".................kkgggqqqqqgggkk....."
    "................kggggqqqqqqqggggk...."
    "...............kggggggqqqqqggggggk..."
    "..............kgggggggqqqqqgggggggk.."
    "..............kggggggggqqqggggggggk.."
    ".............kgggbbbgggggggggbbbgggk."
    ".............kggbhhbbgggggggbhhbbggk."
    ".............kggbhhbbgggggggbhhbbggk."
    "..........kkkkggbbbbbgggggggbbbbbggk."
    "........kkggkgggbbbhbgggggggbbbhbgggk"
    ".......kggggkggggbbbgwwpppwwgbbbggggk"
    "......kggggggkcccggggwwwpwwwggggccck."
    ".....kgggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer cocoaBlink0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkqqqqqkkkgk....."
    ".................kkgggqqqqqgggkk....."
    "................kggggqqqqqqqggggk...."
    "...............kggggggqqqqqggggggk..."
    "..............kgggggggqqqqqgggggggk.."
    "..............kggggggggqqqggggggggk.."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    ".............kggbgggbgggggggbgggbggk."
    "............kkgggbbbgggggggggbbbgggk."
    ".........kkkkgggggggggggggggggggggggk"
    "........kgggkggggggggwwpppwwggggggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwkggggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer cocoaHappy0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkqqqqqkkkgk....."
    ".................kkgggqqqqqgggkk....."
    "................kggggqqqqqqqggggk...."
    "...............kggggggqqqqqggggggk..."
    "..............kgggggggqqqqqgggggggk.."
    "..............kggggggggqqqggggggggk.."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    "............kkgggbbbgggggggggbbbgggk."
    ".........kkkkgggbgggbgggggggbgggbgggk"
    "........kgggkggggggggwwpppwwggggggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwkggggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer cocoaHappy1 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kgggk.......kgggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggpppgk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggk.kggpppggk..."
    "................kggppggk.kggpppgk...."
    "................kggppgkkkkkgppggk...."
    ".................kgkkkqqqqqkkkgk....."
    ".................kkgggqqqqqgggkk....."
    "................kggggqqqqqqqggggk...."
    "...............kggggggqqqqqggggggk..."
    "..............kgggggggqqqqqgggggggk.."
    "..............kggggggggqqqggggggggk.."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    ".............kgggggggggggggggggggggk."
    "..........kkkkgggbbbgggggggggbbbgggk."
    "........kkggkgggbgggbgggggggbgggbgggk"
    ".......kggggkggggggggwwpppwwggggggggk"
    "......kggggggkcccggggwwwpwwwggggccck."
    ".....kgggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkgggggggggggggggkkkkkkkkkk......."
    "kwwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer cocoaCrouch0 = {3, 7, 40, 35,
    "....................kkk.........kkk....."
    "...................kgggk.......kgggk...."
    "..................kgggggk.....kgggggk..."
    "..................kggggggk...kggggggk..."
    "..................kggppggk...kggppggk..."
    "..................kggppggk...kggppggk..."
    "..................kggpppgk...kggpppgk..."
    "..................kggpppggk.kggpppggk..."
    "..................kggpppggk.kggpppggk..."
    "..................kggpppggk.kggpppggk..."
    "...................kggppggk.kggpppgk...."
    "...................kggppgkkkkkgppggk...."
    "....................kgkkkqqqqqkkkgk....."
    "....................kkgggqqqqqgggkk....."
    "...................kggggqqqqqqqggggk...."
    "..................kggggggqqqqqggggggk..."
    ".................kgggggggqqqqqgggggggk.."
    ".................kggggggggqqqggggggggk.."
    "................kgggbbbgggggggggbbbgggk."
    "................kggbhhbbgggggggbhhbbggk."
    "...........kkkkkkggbhhbbgggggggbhhbbggk."
    ".........kkgggggkggbbbbbgggggggbbbbbggk."
    ".......kkggggggkgggbbbhbgggggggbbbhbgggk"
    "......kggggggggkggggbbbgwwpppwwgbbbggggk"
    "...kkkggggggggggkcccggggwwwpwwwggggccck."
    "..kwkgggggggggggkccgggggwwmwmwwgggggcck."
    ".kwwkggggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwkggggggggggggggkggggggwwwggggggk...."
    "kwwwkgggggggggggggggkkkgggggggggkkk....."
    "kwwwkgggggggggggggggwwwkkkkkkkkk........"
    ".kwwwkggggkkkkkgggggwwwwwwkkkggk........"
    "..kwwwkggkwwwwwkggggwwwwwkwwwkk........."
    "...kkk.kkwwwwwwwkgggwwwwkwwwwwk........."
    "........kwwwwwwwkgggkkwwkwwwwwk........."
    ".........kkkkkkkkkkk..kkkkkkkk.........."};

static const Layer cocoaAir0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkqqqqqkkk......."
    "..............kggggggkkgggqqqqqgggkk....."
    "...............kkgggkggggqqqqqqqggggk...."
    ".................kkkggggggqqqqqggggggk..."
    "..................kgggggggqqqqqgggggggk.."
    "..................kggggggggqqqggggggggk.."
    ".................kgggbbbgggggggggbbbgggk."
    ".................kggbhhbbgggggggbhhbbggk."
    ".................kggbhhbbgggggggbhhbbggk."
    ".................kggbbbbbgggggggbbbbbggk."
    "............kkkkkgggbbbhbgggggggbbbhbgggk"
    "...kkkk...kkggggkggggbbbgwwpppwwgbbbggggk"
    "..kwwwwkkkgggggggkcccggggwwwpwwwggggccck."
    ".kwwwwwkgggggggggkccgggggwwmwmwwgggggcck."
    ".kwwwwkgggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwwwkgggggggggggggkggggggwwwggggggk...."
    ".kwwwkgggggggggggggggkkkgggggggggkkk....."
    ".kwwwkggggggggggggggwwwwkkkkkkkkk........"
    "..kwwkggggggggggggggwwkkkwwwwkkk........."
    "...kkkggggggggggggggwkwwwkkwkwwwk........"
    ".....kggggggggggggggkwwwwwwkwwwwwk......."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk......."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk........"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer cocoaAirHappy0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkqqqqqkkk......."
    "..............kggggggkkgggqqqqqgggkk....."
    "...............kkgggkggggqqqqqqqggggk...."
    ".................kkkggggggqqqqqggggggk..."
    "..................kgggggggqqqqqgggggggk.."
    "..................kggggggggqqqggggggggk.."
    ".................kgggggggggggggggggggggk."
    ".................kgggggggggggggggggggggk."
    ".................kgggggggggggggggggggggk."
    ".................kgggbbbgggggggggbbbgggk."
    "............kkkkkgggbgggbgggggggbgggbgggk"
    "...kkkk...kkggggkggggggggwwpppwwggggggggk"
    "..kwwwwkkkgggggggkcccggggwwwpwwwggggccck."
    ".kwwwwwkgggggggggkccgggggwwmwmwwgggggcck."
    ".kwwwwkgggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwwwkgggggggggggggkggggggwwwggggggk...."
    ".kwwwkgggggggggggggggkkkgggggggggkkk....."
    ".kwwwkggggggggggggggwwwwkkkkkkkkk........"
    "..kwwkggggggggggggggwwkkkwwwwkkk........."
    "...kkkggggggggggggggwkwwwkkwkwwwk........"
    ".....kggggggggggggggkwwwwwwkwwwwwk......."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk......."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk........"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer cocoaSleep0 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkqqqqqkkk......."
    "..............kggggggkkgggqqqqqgggkk....."
    "...............kkgggkggggqqqqqqqggggk...."
    ".................kkkggggggqqqqqggggggk..."
    "..............kkkkkgggggggqqqqqgggggggk.."
    "..........kkkkggggkggggggggqqqggggggggk.."
    "........kkgggggggkgggggggggggggggggggggk."
    "......kkgggggggggkgggggggggggggggggggggk."
    "...kkkgggggggggggkggbgggbgggggggbgggbggk."
    "..kwwkgggggggggggkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggkgggggggggggggggggggggggk"
    ".kwwkgggggggggggkggggggggwwpppwwggggggggk"
    "kwwwkggggggggggggkcccggggwwwpwwwggggccck."
    ".kwwwkggggggkkkkgkccgggggwwmwmwwgggggcck."
    ".kwwwkgggggkwwwwkgkkgggggwwwwwwwgggggkk.."
    "..kwwwkkggkwwwwwwkggkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkgggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer cocoaSleep1 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggk............."
    "............kgggggggggkkggggk............"
    ".............kggggggggggkpkkkkk.........."
    ".............kgggggggggkkkqqqqqkkk......."
    "..............kggggggkkgggqqqqqgggkk....."
    "...............kkgggkggggqqqqqqqggggk...."
    "..............kkkkkkggggggqqqqqggggggk..."
    "..........kkkkggggkgggggggqqqqqgggggggk.."
    "........kkggggggggkggggggggqqqggggggggk.."
    ".......kgggggggggkgggggggggggggggggggggk."
    "......kggggggggggkgggggggggggggggggggggk."
    "...kkkgggggggggggkggbgggbgggggggbgggbggk."
    "..kwkggggggggggggkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggkgggggggggggggggggggggggk"
    ".kwwkgggggggggggkggggggggwwpppwwggggggggk"
    "kwwwkggggggggggggkcccggggwwwpwwwggggccck."
    ".kwwwkggggggkkkkgkccgggggwwmwmwwgggggcck."
    ".kwwwwkggggkwwwwkgkkgggggwwwwwwwgggggkk.."
    "..kwwwwkggkwwwwwwkggkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkgggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer pandaSit0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kdddk.......kdddk...."
    "...............kdddddk.....kdddddk..."
    "...............kddddddk...kddddddk..."
    "...............kddppddk...kddppddk..."
    "...............kddppddk...kddppddk..."
    "...............kddpppdk...kddpppdk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "................kddppddk.kddpppdk...."
    "................kddppdkkkkkdppddk...."
    ".................kdkkkgggggkkkdk....."
    ".................kkdgggggggggdkk....."
    "................kddddgggggggddddk...."
    "...............kdddddgggggggdddddk..."
    "..............kdddddddgggggdddddddk.."
    "..............kddnnnddgggggddnnnddk.."
    ".............kddnbbbndgggggdnbbbnddk."
    ".............kddbhhbbdgggggdbhhbbddk."
    ".............kddbhhbbdgggggdbhhbbddk."
    "............kkddbbbbbdgggggdbbbbbddk."
    ".........kkkkdddbbbhbdgggggdbbbhbdddk"
    "........kdddkdddnbbbnwwpppwwnbbbndddk"
    ".......kdddddkcccddddwwwpwwwddddccck."
    "......kddddddkccddddgwwmwmwwgddddcck."
    "...kkkddddddddkkdddggwwwwwwwggdddkk.."
    "..kwwkddddddddddkggggggwwwggggggk...."
    ".kwwkddddddddddddkkkgggggggggkkk....."
    ".kwwkddddddddddddddgkkkkkkkkkk......."
    "kwwwkddddddddddddddggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    "..kwwwkddddkkkkddggkkkgggkkkk........"
    "...kkkkkddkwwwwkdgkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer pandaSit1 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kdddk.......kdddk...."
    "...............kdddddk.....kdddddk..."
    "...............kddddddk...kddddddk..."
    "...............kddppddk...kddppddk..."
    "...............kddppddk...kddppddk..."
    "...............kddpppdk...kddpppdk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "................kddppddk.kddpppdk...."
    "................kddppdkkkkkdppddk...."
    ".................kdkkkgggggkkkdk....."
    ".................kkdgggggggggdkk....."
    "................kddddgggggggddddk...."
    "...............kdddddgggggggdddddk..."
    "..............kdddddddgggggdddddddk.."
    "..............kddnnnddgggggddnnnddk.."
    ".............kddnbbbndgggggdnbbbnddk."
    ".............kddbhhbbdgggggdbhhbbddk."
    ".............kddbhhbbdgggggdbhhbbddk."
    "..........kkkkddbbbbbdgggggdbbbbbddk."
    "........kkddkdddbbbhbdgggggdbbbhbdddk"
    ".......kddddkdddnbbbnwwpppwwnbbbndddk"
    "......kddddddkcccddddwwwpwwwddddccck."
    ".....kdddddddkccddddgwwmwmwwgddddcck."
    "...kkkddddddddkkdddggwwwwwwwggdddkk.."
    "..kwwkddddddddddkggggggwwwggggggk...."
    ".kwwkddddddddddddkkkgggggggggkkk....."
    ".kwwkddddddddddddddgkkkkkkkkkk......."
    "kwwwwkdddddddddddddggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    "..kwwwkddddkkkkddggkkkgggkkkk........"
    "...kkkkkddkwwwwkdgkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer pandaBlink0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kdddk.......kdddk...."
    "...............kdddddk.....kdddddk..."
    "...............kddddddk...kddddddk..."
    "...............kddppddk...kddppddk..."
    "...............kddppddk...kddppddk..."
    "...............kddpppdk...kddpppdk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "................kddppddk.kddpppdk...."
    "................kddppdkkkkkdppddk...."
    ".................kdkkkgggggkkkdk....."
    ".................kkdgggggggggdkk....."
    "................kddddgggggggddddk...."
    "...............kdddddgggggggdddddk..."
    "..............kdddddddgggggdddddddk.."
    "..............kdddddddgggggdddddddk.."
    ".............kddddddddgggggddddddddk."
    ".............kddddddddgggggddddddddk."
    ".............kddbdddbdgggggdbdddbddk."
    "............kkdddbbbddgggggddbbbdddk."
    ".........kkkkdddddddddgggggdddddddddk"
    "........kdddkddddddddwwpppwwddddddddk"
    ".......kdddddkcccddddwwwpwwwddddccck."
    "......kddddddkccddddgwwmwmwwgddddcck."
    "...kkkddddddddkkdddggwwwwwwwggdddkk.."
    "..kwwkddddddddddkggggggwwwggggggk...."
    ".kwwkddddddddddddkkkgggggggggkkk....."
    ".kwwkddddddddddddddgkkkkkkkkkk......."
    "kwwwkddddddddddddddggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    "..kwwwkddddkkkkddggkkkgggkkkk........"
    "...kkkkkddkwwwwkdgkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer pandaHappy0 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kdddk.......kdddk...."
    "...............kdddddk.....kdddddk..."
    "...............kddddddk...kddddddk..."
    "...............kddppddk...kddppddk..."
    "...............kddppddk...kddppddk..."
    "...............kddpppdk...kddpppdk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "................kddppddk.kddpppdk...."
    "................kddppdkkkkkdppddk...."
    ".................kdkkkgggggkkkdk....."
    ".................kkdgggggggggdkk....."
    "................kddddgggggggddddk...."
    "...............kdddddgggggggdddddk..."
    "..............kdddddddgggggdddddddk.."
    "..............kdddddddgggggdddddddk.."
    ".............kddddddddgggggddddddddk."
    ".............kddddddddgggggddddddddk."
    ".............kddddddddgggggddddddddk."
    "............kkdddbbbddgggggddbbbdddk."
    ".........kkkkdddbdddbdgggggdbdddbdddk"
    "........kdddkddddddddwwpppwwddddddddk"
    ".......kdddddkcccddddwwwpwwwddddccck."
    "......kddddddkccddddgwwmwmwwgddddcck."
    "...kkkddddddddkkdddggwwwwwwwggdddkk.."
    "..kwwkddddddddddkggggggwwwggggggk...."
    ".kwwkddddddddddddkkkgggggggggkkk....."
    ".kwwkddddddddddddddgkkkkkkkkkk......."
    "kwwwkddddddddddddddggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    "..kwwwkddddkkkkddggkkkgggkkkk........"
    "...kkkkkddkwwwwkdgkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer pandaHappy1 = {4, 4, 37, 38,
    ".................kkk.........kkk....."
    "................kdddk.......kdddk...."
    "...............kdddddk.....kdddddk..."
    "...............kddddddk...kddddddk..."
    "...............kddppddk...kddppddk..."
    "...............kddppddk...kddppddk..."
    "...............kddpppdk...kddpppdk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "...............kddpppddk.kddpppddk..."
    "................kddppddk.kddpppdk...."
    "................kddppdkkkkkdppddk...."
    ".................kdkkkgggggkkkdk....."
    ".................kkdgggggggggdkk....."
    "................kddddgggggggddddk...."
    "...............kdddddgggggggdddddk..."
    "..............kdddddddgggggdddddddk.."
    "..............kdddddddgggggdddddddk.."
    ".............kddddddddgggggddddddddk."
    ".............kddddddddgggggddddddddk."
    ".............kddddddddgggggddddddddk."
    "..........kkkkdddbbbddgggggddbbbdddk."
    "........kkddkdddbdddbdgggggdbdddbdddk"
    ".......kddddkddddddddwwpppwwddddddddk"
    "......kddddddkcccddddwwwpwwwddddccck."
    ".....kdddddddkccddddgwwmwmwwgddddcck."
    "...kkkddddddddkkdddggwwwwwwwggdddkk.."
    "..kwwkddddddddddkggggggwwwggggggk...."
    ".kwwkddddddddddddkkkgggggggggkkk....."
    ".kwwkddddddddddddddgkkkkkkkkkk......."
    "kwwwwkdddddddddddddggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    ".kwwwkddddddddddddgggggggggggk......."
    "..kwwwkddddkkkkddggkkkgggkkkk........"
    "...kkkkkddkwwwwkdgkwwwkgkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer pandaCrouch0 = {3, 7, 40, 35,
    "....................kkk.........kkk....."
    "...................kdddk.......kdddk...."
    "..................kdddddk.....kdddddk..."
    "..................kddddddk...kddddddk..."
    "..................kddppddk...kddppddk..."
    "..................kddppddk...kddppddk..."
    "..................kddpppdk...kddpppdk..."
    "..................kddpppddk.kddpppddk..."
    "..................kddpppddk.kddpppddk..."
    "..................kddpppddk.kddpppddk..."
    "...................kddppddk.kddpppdk...."
    "...................kddppdkkkkkdppddk...."
    "....................kdkkkgggggkkkdk....."
    "....................kkdgggggggggdkk....."
    "...................kddddgggggggddddk...."
    "..................kdddddgggggggdddddk..."
    ".................kdddddddgggggdddddddk.."
    ".................kddnnnddgggggddnnnddk.."
    "................kddnbbbndgggggdnbbbnddk."
    "................kddbhhbbdgggggdbhhbbddk."
    "...........kkkkkkddbhhbbdgggggdbhhbbddk."
    ".........kkdddddkddbbbbbdgggggdbbbbbddk."
    ".......kkddddddkdddbbbhbdgggggdbbbhbdddk"
    "......kddddddddkdddnbbbnwwpppwwnbbbndddk"
    "...kkkddddddddddkcccddddwwwpwwwddddccck."
    "..kwkdddddddddddkccddddgwwmwmwwgddddcck."
    ".kwwkddddddddddddkkdddggwwwwwwwggdddkk.."
    "kwwwkddddddddddddddkggggggwwwggggggk...."
    "kwwwkdddddddddddddddkkkgggggggggkkk....."
    "kwwwkddddddddddddddggggkkkkkkkkk........"
    ".kwwwkddddkkkkkddddgggggggkkkggk........"
    "..kwwwkddkwwwwwkddgggggggkwwwkk........."
    "...kkk.kkwwwwwwwkdggggggkwwwwwk........."
    "........kwwwwwwwkgggkkggkwwwwwk........."
    ".........kkkkkkkkkkk..kkkkkkkk.........."};

static const Layer pandaAir0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkddddkkk................"
    "...............kkkkddddddkk.............."
    ".............kkddddkkkdddddk............."
    "............kdddddddddkkddddk............"
    ".............kddddddddddkpkkkkk.........."
    ".............kdddddddddkkkgggggkkk......."
    "..............kddddddkkdgggggggggdkk....."
    "...............kkdddkddddgggggggddddk...."
    ".................kkkdddddgggggggdddddk..."
    "..................kdddddddgggggdddddddk.."
    "..................kddnnnddgggggddnnnddk.."
    ".................kddnbbbndgggggdnbbbnddk."
    ".................kddbhhbbdgggggdbhhbbddk."
    ".................kddbhhbbdgggggdbhhbbddk."
    ".................kddbbbbbdgggggdbbbbbddk."
    "............kkkkkdddbbbhbdgggggdbbbhbdddk"
    "...kkkk...kkddddkdddnbbbnwwpppwwnbbbndddk"
    "..kwwwwkkkdddddddkcccddddwwwpwwwddddccck."
    ".kwwwwwkdddddddddkccddddgwwmwmwwgddddcck."
    ".kwwwwkdddddddddddkkdddggwwwwwwwggdddkk.."
    "kwwwwwkdddddddddddddkggggggwwwggggggk...."
    ".kwwwkddddddddddddddgkkkgggggggggkkk....."
    ".kwwwkddddddddddddddggggkkkkkkkkk........"
    "..kwwkdddddddddddddgggkkkggggkkk........."
    "...kkkdddddddddddddggkwwwkkgkwwwk........"
    ".....kddddddddddddggkwwwwwwkwwwwwk......."
    "...kkwkdddddddddddggkwwwwwwwkwwwwk......."
    "..kwwwwkdddddddddggggkwwwwwwkwwwk........"
    "..kwwwwwkkdddddggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer pandaAirHappy0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkddddkkk................"
    "...............kkkkddddddkk.............."
    ".............kkddddkkkdddddk............."
    "............kdddddddddkkddddk............"
    ".............kddddddddddkpkkkkk.........."
    ".............kdddddddddkkkgggggkkk......."
    "..............kddddddkkdgggggggggdkk....."
    "...............kkdddkddddgggggggddddk...."
    ".................kkkdddddgggggggdddddk..."
    "..................kdddddddgggggdddddddk.."
    "..................kdddddddgggggdddddddk.."
    ".................kddddddddgggggddddddddk."
    ".................kddddddddgggggddddddddk."
    ".................kddddddddgggggddddddddk."
    ".................kdddbbbddgggggddbbbdddk."
    "............kkkkkdddbdddbdgggggdbdddbdddk"
    "...kkkk...kkddddkddddddddwwpppwwddddddddk"
    "..kwwwwkkkdddddddkcccddddwwwpwwwddddccck."
    ".kwwwwwkdddddddddkccddddgwwmwmwwgddddcck."
    ".kwwwwkdddddddddddkkdddggwwwwwwwggdddkk.."
    "kwwwwwkdddddddddddddkggggggwwwggggggk...."
    ".kwwwkddddddddddddddgkkkgggggggggkkk....."
    ".kwwwkddddddddddddddggggkkkkkkkkk........"
    "..kwwkdddddddddddddgggkkkggggkkk........."
    "...kkkdddddddddddddggkwwwkkgkwwwk........"
    ".....kddddddddddddggkwwwwwwkwwwwwk......."
    "...kkwkdddddddddddggkwwwwwwwkwwwwk......."
    "..kwwwwkdddddddddggggkwwwwwwkwwwk........"
    "..kwwwwwkkdddddggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer pandaSleep0 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkddddkkk................"
    "...............kkkkddddddkk.............."
    ".............kkddddkkkdddddk............."
    "............kdddddddddkkddddk............"
    ".............kddddddddddkpkkkkk.........."
    ".............kdddddddddkkkgggggkkk......."
    "..............kddddddkkdgggggggggdkk....."
    "...............kkdddkddddgggggggddddk...."
    ".................kkkdddddgggggggdddddk..."
    "..............kkkkkdddddddgggggdddddddk.."
    "..........kkkkddddkdddddddgggggdddddddk.."
    "........kkdddddddkddddddddgggggddddddddk."
    "......kkdddddddddkddddddddgggggddddddddk."
    "...kkkdddddddddddkddbdddbdgggggdbdddbddk."
    "..kwwkdddddddddddkdddbbbddgggggddbbbdddk."
    ".kwwkdddddddddddkdddddddddgggggdddddddddk"
    ".kwwkdddddddddddkddddddddwwpppwwddddddddk"
    "kwwwkddddddddddddkcccddddwwwpwwwddddccck."
    ".kwwwkddddddkkkkdkccddddgwwmwmwwgddddcck."
    ".kwwwkdddddkwwwwkdkkdddggwwwwwwwggdddkk.."
    "..kwwwkkddkwwwwwwkdgkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkdggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer pandaSleep1 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkddddkkk................"
    "...............kkkkddddddkk.............."
    ".............kkddddkkkdddddk............."
    "............kdddddddddkkddddk............"
    ".............kddddddddddkpkkkkk.........."
    ".............kdddddddddkkkgggggkkk......."
    "..............kddddddkkdgggggggggdkk....."
    "...............kkdddkddddgggggggddddk...."
    "..............kkkkkkdddddgggggggdddddk..."
    "..........kkkkddddkdddddddgggggdddddddk.."
    "........kkddddddddkdddddddgggggdddddddk.."
    ".......kdddddddddkddddddddgggggddddddddk."
    "......kddddddddddkddddddddgggggddddddddk."
    "...kkkdddddddddddkddbdddbdgggggdbdddbddk."
    "..kwkddddddddddddkdddbbbddgggggddbbbdddk."
    ".kwwkdddddddddddkdddddddddgggggdddddddddk"
    ".kwwkdddddddddddkddddddddwwpppwwddddddddk"
    "kwwwkddddddddddddkcccddddwwwpwwwddddccck."
    ".kwwwkddddddkkkkdkccddddgwwmwmwwgddddcck."
    ".kwwwwkddddkwwwwkdkkdddggwwwwwwwggdddkk.."
    "..kwwwwkddkwwwwwwkdgkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkdggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer cloudSit0 = {4, 15, 41, 27,
    "......................kkkkk.............."
    ".............kkkkk.kkkgggggkkk.kkkkk....."
    "............kdddddkgggggggggggkdddddk...."
    "...........kdddddddkgggggggggkdddddddk..."
    "...........kdddddddkgggggggggkdddddddk..."
    "..........kdddddddkgggggggggggkdddddddk.."
    "..........kddddkkkgggggggggggggkkkddddk.."
    ".........kdddddkgbbbgggggggggbbbgkdddddk."
    ".........kdddddkbhhbbgggggggbhhbbkdddddk."
    ".........kdddddkbhhbbgggggggbhhbbkdddddk."
    "........kddddddkbbbbbgggggggbbbbbkddddddk"
    "........kddddddkbbbhbgggggggbbbhbkddddddk"
    "........kddddddkgbbbgwwpppwwgbbbgkddddddk"
    ".......kkddddddkcggggwwwpwwwggggckddddddk"
    "......kgkdddddkcgggggwwmwmwwgggggckdddddk"
    "...kkkggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwkggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwkgggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwkggggkddkgggggggkkkkkkkkkk......kddk."
    "kwwwkgggggkkgggggggwwwwwwwwwgk.......kk.."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    "..kwwwkggggkkkkggggkkkwwwkkkk............"
    "...kkkkkggkwwwwkggkwwwkwkwwwk............"
    "........kkwwwwwwkkwwwwwkwwwwwk..........."
    ".........kwwwwwwkkwwwwwkwwwwwk..........."
    "..........kkkkkkkkkkkkkkkkkkk............"};

static const Layer cloudSit1 = {4, 15, 41, 27,
    "......................kkkkk.............."
    ".............kkkkk.kkkgggggkkk.kkkkk....."
    "............kdddddkgggggggggggkdddddk...."
    "...........kdddddddkgggggggggkdddddddk..."
    "...........kdddddddkgggggggggkdddddddk..."
    "..........kdddddddkgggggggggggkdddddddk.."
    "..........kddddkkkgggggggggggggkkkddddk.."
    ".........kdddddkgbbbgggggggggbbbgkdddddk."
    ".........kdddddkbhhbbgggggggbhhbbkdddddk."
    ".........kdddddkbhhbbgggggggbhhbbkdddddk."
    "........kddddddkbbbbbgggggggbbbbbkddddddk"
    "........kddddddkbbbhbgggggggbbbhbkddddddk"
    ".......kkddddddkgbbbgwwpppwwgbbbgkddddddk"
    "......kgkddddddkcggggwwwpwwwggggckddddddk"
    ".....kggkdddddkcgggggwwmwmwwgggggckdddddk"
    "...kkkggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwkggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwkgggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwkggggkddkgggggggkkkkkkkkkk......kddk."
    "kwwwwkggggkkgggggggwwwwwwwwwgk.......kk.."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    "..kwwwkggggkkkkggggkkkwwwkkkk............"
    "...kkkkkggkwwwwkggkwwwkwkwwwk............"
    "........kkwwwwwwkkwwwwwkwwwwwk..........."
    ".........kwwwwwwkkwwwwwkwwwwwk..........."
    "..........kkkkkkkkkkkkkkkkkkk............"};

static const Layer cloudBlink0 = {4, 15, 41, 27,
    "......................kkkkk.............."
    ".............kkkkk.kkkgggggkkk.kkkkk....."
    "............kdddddkgggggggggggkdddddk...."
    "...........kdddddddkgggggggggkdddddddk..."
    "...........kdddddddkgggggggggkdddddddk..."
    "..........kdddddddkgggggggggggkdddddddk.."
    "..........kddddkkkgggggggggggggkkkddddk.."
    ".........kdddddkgggggggggggggggggkdddddk."
    ".........kdddddkgggggggggggggggggkdddddk."
    ".........kdddddkbgggbgggggggbgggbkdddddk."
    "........kddddddkgbbbgggggggggbbbgkddddddk"
    "........kddddddkgggggggggggggggggkddddddk"
    "........kddddddkgggggwwpppwwgggggkddddddk"
    ".......kkddddddkcggggwwwpwwwggggckddddddk"
    "......kgkdddddkcgggggwwmwmwwgggggckdddddk"
    "...kkkggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwkggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwkgggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwkggggkddkgggggggkkkkkkkkkk......kddk."
    "kwwwkgggggkkgggggggwwwwwwwwwgk.......kk.."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    "..kwwwkggggkkkkggggkkkwwwkkkk............"
    "...kkkkkggkwwwwkggkwwwkwkwwwk............"
    "........kkwwwwwwkkwwwwwkwwwwwk..........."
    ".........kwwwwwwkkwwwwwkwwwwwk..........."
    "..........kkkkkkkkkkkkkkkkkkk............"};

static const Layer cloudHappy0 = {4, 15, 41, 27,
    "......................kkkkk.............."
    ".............kkkkk.kkkgggggkkk.kkkkk....."
    "............kdddddkgggggggggggkdddddk...."
    "...........kdddddddkgggggggggkdddddddk..."
    "...........kdddddddkgggggggggkdddddddk..."
    "..........kdddddddkgggggggggggkdddddddk.."
    "..........kddddkkkgggggggggggggkkkddddk.."
    ".........kdddddkgggggggggggggggggkdddddk."
    ".........kdddddkgggggggggggggggggkdddddk."
    ".........kdddddkgggggggggggggggggkdddddk."
    "........kddddddkgbbbgggggggggbbbgkddddddk"
    "........kddddddkbgggbgggggggbgggbkddddddk"
    "........kddddddkgggggwwpppwwgggggkddddddk"
    ".......kkddddddkcggggwwwpwwwggggckddddddk"
    "......kgkdddddkcgggggwwmwmwwgggggckdddddk"
    "...kkkggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwkggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwkgggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwkggggkddkgggggggkkkkkkkkkk......kddk."
    "kwwwkgggggkkgggggggwwwwwwwwwgk.......kk.."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    "..kwwwkggggkkkkggggkkkwwwkkkk............"
    "...kkkkkggkwwwwkggkwwwkwkwwwk............"
    "........kkwwwwwwkkwwwwwkwwwwwk..........."
    ".........kwwwwwwkkwwwwwkwwwwwk..........."
    "..........kkkkkkkkkkkkkkkkkkk............"};

static const Layer cloudHappy1 = {4, 15, 41, 27,
    "......................kkkkk.............."
    ".............kkkkk.kkkgggggkkk.kkkkk....."
    "............kdddddkgggggggggggkdddddk...."
    "...........kdddddddkgggggggggkdddddddk..."
    "...........kdddddddkgggggggggkdddddddk..."
    "..........kdddddddkgggggggggggkdddddddk.."
    "..........kddddkkkgggggggggggggkkkddddk.."
    ".........kdddddkgggggggggggggggggkdddddk."
    ".........kdddddkgggggggggggggggggkdddddk."
    ".........kdddddkgggggggggggggggggkdddddk."
    "........kddddddkgbbbgggggggggbbbgkddddddk"
    "........kddddddkbgggbgggggggbgggbkddddddk"
    ".......kkddddddkgggggwwpppwwgggggkddddddk"
    "......kgkddddddkcggggwwwpwwwggggckddddddk"
    ".....kggkdddddkcgggggwwmwmwwgggggckdddddk"
    "...kkkggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwkggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwkgggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwkggggkddkgggggggkkkkkkkkkk......kddk."
    "kwwwwkggggkkgggggggwwwwwwwwwgk.......kk.."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    ".kwwwkgggggggggggggwwwwwwwwwgk..........."
    "..kwwwkggggkkkkggggkkkwwwkkkk............"
    "...kkkkkggkwwwwkggkwwwkwkwwwk............"
    "........kkwwwwwwkkwwwwwkwwwwwk..........."
    ".........kwwwwwwkkwwwwwkwwwwwk..........."
    "..........kkkkkkkkkkkkkkkkkkk............"};

static const Layer cloudCrouch0 = {3, 18, 44, 24,
    ".........................kkkkk.............."
    "................kkkkk.kkkgggggkkk.kkkkk....."
    "...............kdddddkgggggggggggkdddddk...."
    "..............kdddddddkgggggggggkdddddddk..."
    "..............kdddddddkgggggggggkdddddddk..."
    ".............kdddddddkgggggggggggkdddddddk.."
    ".............kddddkkkgggggggggggggkkkddddk.."
    "............kdddddkgbbbgggggggggbbbgkdddddk."
    "............kdddddkbhhbbgggggggbhhbbkdddddk."
    "...........kkdddddkbhhbbgggggggbhhbbkdddddk."
    ".........kkkddddddkbbbbbgggggggbbbbbkddddddk"
    ".......kkggkddddddkbbbhbgggggggbbbhbkddddddk"
    "......kggggkddddddkgbbbgwwpppwwgbbbgkddddddk"
    "...kkkgggggkddddddkcggggwwwpwwwggggckddddddk"
    "..kwkggggggkdddddkcgggggwwmwmwwgggggckdddddk"
    ".kwwkggggggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "kwwwkggggggkddddkggkggggggwwwggggggk..kddddk"
    "kwwwkggggggkddddkgggkkkgggggggggkkk...kddddk"
    "kwwwkgggggggkddkggggwwwkkkkkkkkk.......kddk."
    ".kwwwkggggkkkkkgggggwwwwwwkkkggk........kk.."
    "..kwwwkggkwwwwwkggggwwwwwkwwwkk............."
    "...kkk.kkwwwwwwwkgggwwwwkwwwwwk............."
    "........kwwwwwwwkgggkkwwkwwwwwk............."
    ".........kkkkkkkkkkk..kkkkkkkk.............."};

static const Layer cloudAir0 = {3, 10, 45, 28,
    "..........................kkkkk.............."
    ".................kkkkk.kkkgggggkkk.kkkkk....."
    "................kdddddkgggggggggggkdddddk...."
    "...............kdddddddkgggggggggkdddddddk..."
    "...............kdddddddkgggggggggkdddddddk..."
    "..............kdddddddkgggggggggggkdddddddk.."
    "..............kddddkkkgggggggggggggkkkddddk.."
    ".............kdddddkgbbbgggggggggbbbgkdddddk."
    ".............kdddddkbhhbbgggggggbhhbbkdddddk."
    ".............kdddddkbhhbbgggggggbhhbbkdddddk."
    "............kddddddkbbbbbgggggggbbbbbkddddddk"
    "............kddddddkbbbhbgggggggbbbhbkddddddk"
    "...kkkk...kkkddddddkgbbbgwwpppwwgbbbgkddddddk"
    "..kwwwwkkkggkddddddkcggggwwwpwwwggggckddddddk"
    ".kwwwwwkggggkdddddkcgggggwwmwmwwgggggckdddddk"
    ".kwwwwkgggggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "kwwwwwkgggggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwwkggggggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwwkgggggggkddkgggwwwwkkkkkkkkk.......kddk."
    "..kwwkggggggggkkggggwwkkkwwwwkkk.........kk.."
    "...kkkggggggggggggggwkwwwkkwkwwwk............"
    ".....kggggggggggggggkwwwwwwkwwwwwk..........."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk..........."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk............"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk............."
    ".kwwwwwwkkkkkkkkkkk.....kkk.................."
    "..kwwwwk....................................."
    "...kkkk......................................"};

static const Layer cloudAirHappy0 = {3, 10, 45, 28,
    "..........................kkkkk.............."
    ".................kkkkk.kkkgggggkkk.kkkkk....."
    "................kdddddkgggggggggggkdddddk...."
    "...............kdddddddkgggggggggkdddddddk..."
    "...............kdddddddkgggggggggkdddddddk..."
    "..............kdddddddkgggggggggggkdddddddk.."
    "..............kddddkkkgggggggggggggkkkddddk.."
    ".............kdddddkgggggggggggggggggkdddddk."
    ".............kdddddkgggggggggggggggggkdddddk."
    ".............kdddddkgggggggggggggggggkdddddk."
    "............kddddddkgbbbgggggggggbbbgkddddddk"
    "............kddddddkbgggbgggggggbgggbkddddddk"
    "...kkkk...kkkddddddkgggggwwpppwwgggggkddddddk"
    "..kwwwwkkkggkddddddkcggggwwwpwwwggggckddddddk"
    ".kwwwwwkggggkdddddkcgggggwwmwmwwgggggckdddddk"
    ".kwwwwkgggggkdddddkkgggggwwwwwwwgggggkkdddddk"
    "kwwwwwkgggggkddddkggkggggggwwwggggggk..kddddk"
    ".kwwwkggggggkddddkgggkkkgggggggggkkk...kddddk"
    ".kwwwkgggggggkddkgggwwwwkkkkkkkkk.......kddk."
    "..kwwkggggggggkkggggwwkkkwwwwkkk.........kk.."
    "...kkkggggggggggggggwkwwwkkwkwwwk............"
    ".....kggggggggggggggkwwwwwwkwwwwwk..........."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk..........."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk............"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk............."
    ".kwwwwwwkkkkkkkkkkk.....kkk.................."
    "..kwwwwk....................................."
    "...kkkk......................................"};

static const Layer cloudSleep0 = {2, 23, 45, 19,
    "..........................kkkkk.............."
    ".................kkkkk.kkkgggggkkk.kkkkk....."
    "................kdddddkgggggggggggkdddddk...."
    "...............kdddddddkgggggggggkdddddddk..."
    "...............kdddddddkgggggggggkdddddddk..."
    "..............kdddddddkgggggggggggkdddddddk.."
    "..........kkkkkddddkkkgggggggggggggkkkddddk.."
    "........kkgggkdddddkgggggggggggggggggkdddddk."
    "......kkgggggkdddddkgggggggggggggggggkdddddk."
    "...kkkgggggggkdddddkbgggbgggggggbgggbkdddddk."
    "..kwwkggggggkddddddkgbbbgggggggggbbbgkddddddk"
    ".kwwkgggggggkddddddkgggggggggggggggggkddddddk"
    ".kwwkgggggggkddddddkgggggwwpppwwgggggkddddddk"
    "kwwwkgggggggkddddddkcggggwwwpwwwggggckddddddk"
    ".kwwwkggggggkdddddkcgggggwwmwmwwgggggckdddddk"
    ".kwwwkgggggkkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwwkkggkwkddddkggkggggggwwwggggggk..kddddk"
    "...kkkk.kkkwkddddkgggkkkgggggggggkkk...kddddk"
    "..........kkkkddkkkkkkk.kkkkkkkkk.......kddk."};

static const Layer cloudSleep1 = {2, 23, 45, 19,
    "..........................kkkkk.............."
    ".................kkkkk.kkkgggggkkk.kkkkk....."
    "................kdddddkgggggggggggkdddddk...."
    "...............kdddddddkgggggggggkdddddddk..."
    "..............kkdddddddkgggggggggkdddddddk..."
    "..........kkkkkdddddddkgggggggggggkdddddddk.."
    "........kkggggkddddkkkgggggggggggggkkkddddk.."
    ".......kgggggkdddddkgggggggggggggggggkdddddk."
    "......kggggggkdddddkgggggggggggggggggkdddddk."
    "...kkkgggggggkdddddkbgggbgggggggbgggbkdddddk."
    "..kwkgggggggkddddddkgbbbgggggggggbbbgkddddddk"
    ".kwwkgggggggkddddddkgggggggggggggggggkddddddk"
    ".kwwkgggggggkddddddkgggggwwpppwwgggggkddddddk"
    "kwwwkgggggggkddddddkcggggwwwpwwwggggckddddddk"
    ".kwwwkggggggkdddddkcgggggwwmwmwwgggggckdddddk"
    ".kwwwwkggggkkdddddkkgggggwwwwwwwgggggkkdddddk"
    "..kwwwwkggkwkddddkggkggggggwwwggggggk..kddddk"
    "...kkkk.kkkwkddddkgggkkkgggggggggkkk...kddddk"
    "..........kkkkddkkkkkkk.kkkkkkkkk.......kddk."};

static const Layer peachSit0 = {4, 6, 37, 36,
    ".................kkkk.......kkkk....."
    "................kggggk.....kggggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggkkkggpppggk..."
    "...............kggpppkgkgkgkpppggk..."
    "................kggpkgkgwgkgkppgk...."
    "................kggkggwwwwwggkggk...."
    ".................kkgggwwwwwgggkk....."
    "................kggggwwwwwwwggggk...."
    "...............kgggggwwwwwwwgggggk..."
    "..............kggggggwwwwwwwggggggk.."
    "..............kgggggggwwwwwgggggggk.."
    ".............kgggbbbggwwwwwggbbbgggk."
    ".............kggbhhbbgggwgggbhhbbggk."
    ".............kggbhhbbgggggggbhhbbggk."
    "............kkggbbbbbgggggggbbbbbggk."
    ".........kkkkgggbbbhbgggggggbbbhbgggk"
    "........kgggkggggbbbgwwpppwwgbbbggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkggggggggggggggwkkkkkkkkkk......."
    "kwwwkggggggggggggggwwwwwwwwwgk......."
    ".kwwwkggggggggggggwwwwwwwwwwwk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer peachSit1 = {4, 6, 37, 36,
    ".................kkkk.......kkkk....."
    "................kggggk.....kggggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggkkkggpppggk..."
    "...............kggpppkgkgkgkpppggk..."
    "................kggpkgkgwgkgkppgk...."
    "................kggkggwwwwwggkggk...."
    ".................kkgggwwwwwgggkk....."
    "................kggggwwwwwwwggggk...."
    "...............kgggggwwwwwwwgggggk..."
    "..............kggggggwwwwwwwggggggk.."
    "..............kgggggggwwwwwgggggggk.."
    ".............kgggbbbggwwwwwggbbbgggk."
    ".............kggbhhbbgggwgggbhhbbggk."
    ".............kggbhhbbgggggggbhhbbggk."
    "..........kkkkggbbbbbgggggggbbbbbggk."
    "........kkggkgggbbbhbgggggggbbbhbgggk"
    ".......kggggkggggbbbgwwpppwwgbbbggggk"
    "......kggggggkcccggggwwwpwwwggggccck."
    ".....kgggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkggggggggggggggwkkkkkkkkkk......."
    "kwwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkggggggggggggwwwwwwwwwwwk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer peachBlink0 = {4, 6, 37, 36,
    ".................kkkk.......kkkk....."
    "................kggggk.....kggggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggkkkggpppggk..."
    "...............kggpppkgkgkgkpppggk..."
    "................kggpkgkgwgkgkppgk...."
    "................kggkggwwwwwggkggk...."
    ".................kkgggwwwwwgggkk....."
    "................kggggwwwwwwwggggk...."
    "...............kgggggwwwwwwwgggggk..."
    "..............kggggggwwwwwwwggggggk.."
    "..............kgggggggwwwwwgggggggk.."
    ".............kggggggggwwwwwggggggggk."
    ".............kggggggggggwggggggggggk."
    ".............kggbgggbgggggggbgggbggk."
    "............kkgggbbbgggggggggbbbgggk."
    ".........kkkkgggggggggggggggggggggggk"
    "........kgggkggggggggwwpppwwggggggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkggggggggggggggwkkkkkkkkkk......."
    "kwwwkggggggggggggggwwwwwwwwwgk......."
    ".kwwwkggggggggggggwwwwwwwwwwwk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer peachHappy0 = {4, 6, 37, 36,
    ".................kkkk.......kkkk....."
    "................kggggk.....kggggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggkkkggpppggk..."
    "...............kggpppkgkgkgkpppggk..."
    "................kggpkgkgwgkgkppgk...."
    "................kggkggwwwwwggkggk...."
    ".................kkgggwwwwwgggkk....."
    "................kggggwwwwwwwggggk...."
    "...............kgggggwwwwwwwgggggk..."
    "..............kggggggwwwwwwwggggggk.."
    "..............kgggggggwwwwwgggggggk.."
    ".............kggggggggwwwwwggggggggk."
    ".............kggggggggggwggggggggggk."
    ".............kgggggggggggggggggggggk."
    "............kkgggbbbgggggggggbbbgggk."
    ".........kkkkgggbgggbgggggggbgggbgggk"
    "........kgggkggggggggwwpppwwggggggggk"
    ".......kgggggkcccggggwwwpwwwggggccck."
    "......kggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkggggggggggggggwkkkkkkkkkk......."
    "kwwwkggggggggggggggwwwwwwwwwgk......."
    ".kwwwkggggggggggggwwwwwwwwwwwk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer peachHappy1 = {4, 6, 37, 36,
    ".................kkkk.......kkkk....."
    "................kggggk.....kggggk...."
    "...............kgggggk.....kgggggk..."
    "...............kggggggk...kggggggk..."
    "...............kggppggk...kggppggk..."
    "...............kggpppgk...kggppggk..."
    "...............kggpppggk.kggpppggk..."
    "...............kggpppggkkkggpppggk..."
    "...............kggpppkgkgkgkpppggk..."
    "................kggpkgkgwgkgkppgk...."
    "................kggkggwwwwwggkggk...."
    ".................kkgggwwwwwgggkk....."
    "................kggggwwwwwwwggggk...."
    "...............kgggggwwwwwwwgggggk..."
    "..............kggggggwwwwwwwggggggk.."
    "..............kgggggggwwwwwgggggggk.."
    ".............kggggggggwwwwwggggggggk."
    ".............kggggggggggwggggggggggk."
    ".............kgggggggggggggggggggggk."
    "..........kkkkgggbbbgggggggggbbbgggk."
    "........kkggkgggbgggbgggggggbgggbgggk"
    ".......kggggkggggggggwwpppwwggggggggk"
    "......kggggggkcccggggwwwpwwwggggccck."
    ".....kgggggggkccgggggwwmwmwwgggggcck."
    "...kkkggggggggkkgggggwwwwwwwgggggkk.."
    "..kwwkggggggggggkggggggwwwggggggk...."
    ".kwwkggggggggggggkkkgggggggggkkk....."
    ".kwwkggggggggggggggwkkkkkkkkkk......."
    "kwwwwkgggggggggggggwwwwwwwwwgk......."
    ".kwwwkggggggggggggwwwwwwwwwwwk......."
    ".kwwwkgggggggggggggwwwwwwwwwgk......."
    "..kwwwkggggkkkkggggkkkwwwkkkk........"
    "...kkkkkggkwwwwkggkwwwkwkwwwk........"
    "........kkwwwwwwkkwwwwwkwwwwwk......."
    ".........kwwwwwwkkwwwwwkwwwwwk......."
    "..........kkkkkkkkkkkkkkkkkkk........"};

static const Layer peachCrouch0 = {3, 9, 40, 33,
    "....................kkkk.......kkkk....."
    "...................kggggk.....kggggk...."
    "..................kgggggk.....kgggggk..."
    "..................kggggggk...kggggggk..."
    "..................kggppggk...kggppggk..."
    "..................kggpppgk...kggppggk..."
    "..................kggpppggk.kggpppggk..."
    "..................kggpppggkkkggpppggk..."
    "..................kggpppkgkgkgkpppggk..."
    "...................kggpkgkgwgkgkppgk...."
    "...................kggkggwwwwwggkggk...."
    "....................kkgggwwwwwgggkk....."
    "...................kggggwwwwwwwggggk...."
    "..................kgggggwwwwwwwgggggk..."
    ".................kggggggwwwwwwwggggggk.."
    ".................kgggggggwwwwwgggggggk.."
    "................kgggbbbggwwwwwggbbbgggk."
    "................kggbhhbbgggwgggbhhbbggk."
    "...........kkkkkkggbhhbbgggggggbhhbbggk."
    ".........kkgggggkggbbbbbgggggggbbbbbggk."
    ".......kkggggggkgggbbbhbgggggggbbbhbgggk"
    "......kggggggggkggggbbbgwwpppwwgbbbggggk"
    "...kkkggggggggggkcccggggwwwpwwwggggccck."
    "..kwkgggggggggggkccgggggwwmwmwwgggggcck."
    ".kwwkggggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwkggggggggggggggkggggggwwwggggggk...."
    "kwwwkgggggggggggggggkkkgggggggggkkk....."
    "kwwwkggggggggggggggwwwwkkkkkkkkk........"
    ".kwwwkggggkkkkkgggggwwwwwwkkkggk........"
    "..kwwwkggkwwwwwkggggwwwwwkwwwkk........."
    "...kkk.kkwwwwwwwkgggwwwwkwwwwwk........."
    "........kwwwwwwwkgggkkwwkwwwwwk........."
    ".........kkkkkkkkkkk..kkkkkkkk.........."};

static const Layer peachAir0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggkk............"
    "............kgggggggggkkgkgkgk.k........."
    ".............kggggggggggkgkgwgkgk........"
    ".............kgggggggggkggwwwwwggk......."
    "..............kggggggkkgggwwwwwgggkk....."
    "...............kkgggkggggwwwwwwwggggk...."
    ".................kkkgggggwwwwwwwgggggk..."
    "..................kggggggwwwwwwwggggggk.."
    "..................kgggggggwwwwwgggggggk.."
    ".................kgggbbbggwwwwwggbbbgggk."
    ".................kggbhhbbgggwgggbhhbbggk."
    ".................kggbhhbbgggggggbhhbbggk."
    ".................kggbbbbbgggggggbbbbbggk."
    "............kkkkkgggbbbhbgggggggbbbhbgggk"
    "...kkkk...kkggggkggggbbbgwwpppwwgbbbggggk"
    "..kwwwwkkkgggggggkcccggggwwwpwwwggggccck."
    ".kwwwwwkgggggggggkccgggggwwmwmwwgggggcck."
    ".kwwwwkgggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwwwkgggggggggggggkggggggwwwggggggk...."
    ".kwwwkggggggggggggggwkkkgggggggggkkk....."
    ".kwwwkggggggggggggggwwwwkkkkkkkkk........"
    "..kwwkgggggggggggggwwwkkkwwwwkkk........."
    "...kkkggggggggggggggwkwwwkkwkwwwk........"
    ".....kggggggggggggggkwwwwwwkwwwwwk......."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk......."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk........"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer peachAirHappy0 = {3, 5, 41, 33,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggkk............"
    "............kgggggggggkkgkgkgk.k........."
    ".............kggggggggggkgkgwgkgk........"
    ".............kgggggggggkggwwwwwggk......."
    "..............kggggggkkgggwwwwwgggkk....."
    "...............kkgggkggggwwwwwwwggggk...."
    ".................kkkgggggwwwwwwwgggggk..."
    "..................kggggggwwwwwwwggggggk.."
    "..................kgggggggwwwwwgggggggk.."
    ".................kggggggggwwwwwggggggggk."
    ".................kggggggggggwggggggggggk."
    ".................kgggggggggggggggggggggk."
    ".................kgggbbbgggggggggbbbgggk."
    "............kkkkkgggbgggbgggggggbgggbgggk"
    "...kkkk...kkggggkggggggggwwpppwwggggggggk"
    "..kwwwwkkkgggggggkcccggggwwwpwwwggggccck."
    ".kwwwwwkgggggggggkccgggggwwmwmwwgggggcck."
    ".kwwwwkgggggggggggkkgggggwwwwwwwgggggkk.."
    "kwwwwwkgggggggggggggkggggggwwwggggggk...."
    ".kwwwkggggggggggggggwkkkgggggggggkkk....."
    ".kwwwkggggggggggggggwwwwkkkkkkkkk........"
    "..kwwkgggggggggggggwwwkkkwwwwkkk........."
    "...kkkggggggggggggggwkwwwkkwkwwwk........"
    ".....kggggggggggggggkwwwwwwkwwwwwk......."
    "...kkwkgggggggggggggkwwwwwwwkwwwwk......."
    "..kwwwwkgggggggggggggkwwwwwwkwwwk........"
    "..kwwwwwkkgggggggggkk.kkwwwk.kkk........."
    ".kwwwwwwkkkkkkkkkkk.....kkk.............."
    "..kwwwwk................................."
    "...kkkk.................................."};

static const Layer peachSleep0 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggkk............"
    "............kgggggggggkkgkgkgk.k........."
    ".............kggggggggggkgkgwgkgk........"
    ".............kgggggggggkggwwwwwggk......."
    "..............kggggggkkgggwwwwwgggkk....."
    "...............kkgggkggggwwwwwwwggggk...."
    ".................kkkgggggwwwwwwwgggggk..."
    "..............kkkkkggggggwwwwwwwggggggk.."
    "..........kkkkggggkgggggggwwwwwgggggggk.."
    "........kkgggggggkggggggggwwwwwggggggggk."
    "......kkgggggggggkggggggggggwggggggggggk."
    "...kkkgggggggggggkggbgggbgggggggbgggbggk."
    "..kwwkgggggggggggkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggkgggggggggggggggggggggggk"
    ".kwwkgggggggggggkggggggggwwpppwwggggggggk"
    "kwwwkggggggggggggkcccggggwwwpwwwggggccck."
    ".kwwwkggggggkkkkgkccgggggwwmwmwwgggggcck."
    ".kwwwkgggggkwwwwkgkkgggggwwwwwwwgggggkk.."
    "..kwwwkkggkwwwwwwkggkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkgggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Layer peachSleep1 = {2, 18, 41, 24,
    "..................kkkk..................."
    "................kkggggkkk................"
    "...............kkkkggggggkk.............."
    ".............kkggggkkkgggggkk............"
    "............kgggggggggkkgkgkgk.k........."
    ".............kggggggggggkgkgwgkgk........"
    ".............kgggggggggkggwwwwwggk......."
    "..............kggggggkkgggwwwwwgggkk....."
    "...............kkgggkggggwwwwwwwggggk...."
    "..............kkkkkkgggggwwwwwwwgggggk..."
    "..........kkkkggggkggggggwwwwwwwggggggk.."
    "........kkggggggggkgggggggwwwwwgggggggk.."
    ".......kgggggggggkggggggggwwwwwggggggggk."
    "......kggggggggggkggggggggggwggggggggggk."
    "...kkkgggggggggggkggbgggbgggggggbgggbggk."
    "..kwkggggggggggggkgggbbbgggggggggbbbgggk."
    ".kwwkgggggggggggkgggggggggggggggggggggggk"
    ".kwwkgggggggggggkggggggggwwpppwwggggggggk"
    "kwwwkggggggggggggkcccggggwwwpwwwggggccck."
    ".kwwwkggggggkkkkgkccgggggwwmwmwwgggggcck."
    ".kwwwwkggggkwwwwkgkkgggggwwwwwwwgggggkk.."
    "..kwwwwkggkwwwwwwkggkggggggwwwggggggk...."
    "...kkkk.kkkwwwwwwkgggkkkgggggggggkkk....."
    "..........kkkkkkkkkkkkk.kkkkkkkkk........"};

static const Frame jinnyFrames[] = {
    {&jinnySit0, 29},
    {&jinnySit1, 29},
    {&jinnyBlink0, 29},
    {&jinnyHappy0, 29},
    {&jinnyHappy1, 29},
    {&jinnyCrouch0, 31},
    {&jinnyAir0, 31},
    {&jinnyAirHappy0, 31},
    {&jinnySleep0, 30},
    {&jinnySleep1, 30},
    {&jinnyAir0, 31},
};
static const Animation jinnyAnimations[] = {{jinnyFrames + 0, 2}, {jinnyFrames + 2, 1}, {jinnyFrames + 3, 2}, {jinnyFrames + 5, 1}, {jinnyFrames + 6, 1}, {jinnyFrames + 7, 1}, {jinnyFrames + 8, 2}, {jinnyFrames + 10, 1}};
static const Color jinnyColors[] = {{'k', 0x543E3A}, {'g', 0x948079}, {'q', 0xFABE6C}, {'w', 0xFFEED0}, {'b', 0x22181C}, {'h', 0xFFFFFF}, {'p', 0xE87882}, {'c', 0xFC9E8A}, {'m', 0x845852}, {'i', 0xFAAAAA}};

static const Frame snowFrames[] = {
    {&snowSit0, 29},
    {&snowSit1, 29},
    {&snowBlink0, 29},
    {&snowHappy0, 29},
    {&snowHappy1, 29},
    {&snowCrouch0, 31},
    {&snowAir0, 31},
    {&snowAirHappy0, 31},
    {&snowSleep0, 30},
    {&snowSleep1, 30},
    {&snowAir0, 31},
};
static const Animation snowAnimations[] = {{snowFrames + 0, 2}, {snowFrames + 2, 1}, {snowFrames + 3, 2}, {snowFrames + 5, 1}, {snowFrames + 6, 1}, {snowFrames + 7, 1}, {snowFrames + 8, 2}, {snowFrames + 10, 1}};
static const Color snowColors[] = {{'k', 0x968694}, {'g', 0xFFFFFF}, {'w', 0xFFFFFF}, {'b', 0x463442}, {'p', 0xFFA8B6}, {'c', 0xFFBAC2}, {'m', 0x968694}, {'h', 0xFFFFFF}};

static const Frame cocoaFrames[] = {
    {&cocoaSit0, 29},
    {&cocoaSit1, 29},
    {&cocoaBlink0, 29},
    {&cocoaHappy0, 29},
    {&cocoaHappy1, 29},
    {&cocoaCrouch0, 31},
    {&cocoaAir0, 31},
    {&cocoaAirHappy0, 31},
    {&cocoaSleep0, 30},
    {&cocoaSleep1, 30},
    {&cocoaAir0, 31},
};
static const Animation cocoaAnimations[] = {{cocoaFrames + 0, 2}, {cocoaFrames + 2, 1}, {cocoaFrames + 3, 2}, {cocoaFrames + 5, 1}, {cocoaFrames + 6, 1}, {cocoaFrames + 7, 1}, {cocoaFrames + 8, 2}, {cocoaFrames + 10, 1}};
static const Color cocoaColors[] = {{'k', 0x684836}, {'g', 0xD0A47C}, {'q', 0xE2BC96}, {'w', 0xFFF2DE}, {'b', 0x3A2624}, {'p', 0xFFA8B6}, {'c', 0xFFBAC2}, {'m', 0x684836}, {'h', 0xFFFFFF}};

static const Frame pandaFrames[] = {
    {&pandaSit0, 29},
    {&pandaSit1, 29},
    {&pandaBlink0, 29},
    {&pandaHappy0, 29},
    {&pandaHappy1, 29},
    {&pandaCrouch0, 31},
    {&pandaAir0, 31},
    {&pandaAirHappy0, 31},
    {&pandaSleep0, 30},
    {&pandaSleep1, 30},
    {&pandaAir0, 31},
};
static const Animation pandaAnimations[] = {{pandaFrames + 0, 2}, {pandaFrames + 2, 1}, {pandaFrames + 3, 2}, {pandaFrames + 5, 1}, {pandaFrames + 6, 1}, {pandaFrames + 7, 1}, {pandaFrames + 8, 2}, {pandaFrames + 10, 1}};
static const Color pandaColors[] = {{'k', 0x3C3444}, {'g', 0xFFFFFF}, {'d', 0x7C748A}, {'w', 0xFFFFFF}, {'b', 0x28202E}, {'p', 0xFFA8B6}, {'c', 0xFFBAC2}, {'m', 0x3C3444}, {'n', 0xCEC8D8}, {'h', 0xFFFFFF}};

static const Frame cloudFrames[] = {
    {&cloudSit0, 29},
    {&cloudSit1, 29},
    {&cloudBlink0, 29},
    {&cloudHappy0, 29},
    {&cloudHappy1, 29},
    {&cloudCrouch0, 31},
    {&cloudAir0, 31},
    {&cloudAirHappy0, 31},
    {&cloudSleep0, 30},
    {&cloudSleep1, 30},
    {&cloudAir0, 31},
};
static const Animation cloudAnimations[] = {{cloudFrames + 0, 2}, {cloudFrames + 2, 1}, {cloudFrames + 3, 2}, {cloudFrames + 5, 1}, {cloudFrames + 6, 1}, {cloudFrames + 7, 1}, {cloudFrames + 8, 2}, {cloudFrames + 10, 1}};
static const Color cloudColors[] = {{'k', 0x5C5C72}, {'g', 0xCED2E0}, {'d', 0xAAAEC4}, {'w', 0xF6F7FB}, {'b', 0x343242}, {'p', 0xFFA8B6}, {'c', 0xFFBAC2}, {'m', 0x5C5C72}, {'h', 0xFFFFFF}};

static const Frame peachFrames[] = {
    {&peachSit0, 29},
    {&peachSit1, 29},
    {&peachBlink0, 29},
    {&peachHappy0, 29},
    {&peachHappy1, 29},
    {&peachCrouch0, 31},
    {&peachAir0, 31},
    {&peachAirHappy0, 31},
    {&peachSleep0, 30},
    {&peachSleep1, 30},
    {&peachAir0, 31},
};
static const Animation peachAnimations[] = {{peachFrames + 0, 2}, {peachFrames + 2, 1}, {peachFrames + 3, 2}, {peachFrames + 5, 1}, {peachFrames + 6, 1}, {peachFrames + 7, 1}, {peachFrames + 8, 2}, {peachFrames + 10, 1}};
static const Color peachColors[] = {{'k', 0x9C6446}, {'g', 0xFFD8AC}, {'w', 0xFFF6E6}, {'b', 0x4A302C}, {'p', 0xFFA8B6}, {'c', 0xFFBAC2}, {'m', 0x9C6446}, {'h', 0xFFFFFF}};

static const Breed breeds[] = {
    {L"Jinny", {jinnyColors, 10}, jinnyAnimations},
    {L"Snow", {snowColors, 8}, snowAnimations},
    {L"Cocoa", {cocoaColors, 9}, cocoaAnimations},
    {L"Panda", {pandaColors, 10}, pandaAnimations},
    {L"Cloud", {cloudColors, 9}, cloudAnimations},
    {L"Peach", {peachColors, 8}, peachAnimations},
};
constexpr int breedCount = 6;

static const Layer heartLayer = {-3, -6, 7, 6,
    ".HH.HH."
    "HWHHHHH"
    "HHHHHHH"
    ".HHHHH."
    "..HHH.."
    "...H..."};
static const Layer sleepLayer = {-2, -6, 5, 5,
    "ZZZZZ"
    "...Z."
    "..Z.."
    ".Z..."
    "ZZZZZ"};
static const Color symbolColors[] = {{'H', 0xFF5C84}, {'W', 0xFFD3DE}, {'Z', 0x8FB4E8}};

static double seconds() {
    static LARGE_INTEGER frequency = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return double(now.QuadPart) / double(frequency.QuadPart);
}

static double randomBetween(double low, double high) { return low + (high - low) * rand() / RAND_MAX; }
static double clamp(double v, double low, double high) { return min(max(v, low), max(low, high)); }

struct Point { double x = 0, y = 0; };

static Point cursor;

static Point readMouse() {
    POINT p = {0, 0};
    if (GetCursorPos(&p)) cursor = {double(p.x), double(p.y)};
    return cursor;
}

static Point mousePosition() { return cursor; }

struct Area { double left, right, floor, ceiling; };

static int monitorDpi(HMONITOR monitor) {
    using Function = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static Function function = [] {
        HMODULE library = LoadLibraryW(L"shcore.dll");
        return library ? reinterpret_cast<Function>(
            reinterpret_cast<void*>(GetProcAddress(library, "GetDpiForMonitor"))) : nullptr;
    }();
    UINT x = 96, y = 96;
    if (function && SUCCEEDED(function(monitor, 0, &x, &y)) && x) return int(x);
    return 96;
}

struct Screen {
    RECT bounds;
    Area area;
    int dpi;
    bool primary;
};

static std::vector<Screen> screens;

static BOOL CALLBACK collectScreen(HMONITOR monitor, HDC, LPRECT, LPARAM) {
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return TRUE;
    Area area = {double(info.rcWork.left), double(info.rcWork.right), double(info.rcWork.bottom), double(info.rcWork.top)};
    screens.push_back({info.rcMonitor, area, monitorDpi(monitor), (info.dwFlags & MONITORINFOF_PRIMARY) != 0});
    return TRUE;
}

static void refreshScreens() {
    std::vector<Screen> old = std::move(screens);
    screens.clear();
    EnumDisplayMonitors(nullptr, nullptr, collectScreen, 0);
    if (screens.empty()) screens = std::move(old);
    if (screens.empty()) screens.push_back({{0, 0, 1280, 720}, {0, 1280, 680, 0}, 96, true});
}

static const Screen& screenAt(Point p) {
    const Screen* best = &screens[0];
    double bestDistance = 1e18;
    for (const Screen& screen : screens) {
        double dx = max(max(screen.bounds.left - p.x, p.x - screen.bounds.right + 1), 0.0);
        double dy = max(max(screen.bounds.top - p.y, p.y - screen.bounds.bottom + 1), 0.0);
        double distance = dx * dx + dy * dy;
        if (distance < bestDistance) {
            bestDistance = distance;
            best = &screen;
        }
    }
    return *best;
}

static const Screen& primaryScreen() {
    for (const Screen& screen : screens) if (screen.primary) return screen;
    return screens[0];
}

static const wchar_t* settingsKey = L"Software\\DesktopRabbit";

static int loadSetting(const std::wstring& name, int fallback) {
    DWORD value = DWORD(fallback), size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER, settingsKey, name.c_str(), RRF_RT_REG_DWORD, nullptr, &value, &size);
    return int(value);
}

static void saveSetting(const std::wstring& name, int value) {
    DWORD data = DWORD(value);
    RegSetKeyValueW(HKEY_CURRENT_USER, settingsKey, name.c_str(), REG_DWORD, &data, sizeof(data));
}

struct Canvas {
    int w, h, originX, originY;
    std::vector<uint32_t> pixels;

    Canvas(int width, int height, int ox, int oy)
        : w(width), h(height), originX(ox), originY(oy), pixels(size_t(width) * size_t(height), 0) {}

    void set(int x, int y, uint32_t rgb, double alpha = 1) {
        x += originX;
        y += originY;
        if (x < 0 || y < 0 || x >= w || y >= h) return;
        uint32_t& target = pixels[size_t(y * w + x)];
        uint32_t source = 0xFF000000 | rgb, result = 0;
        for (int shift = 0; shift < 32; shift += 8) {
            double s = (source >> shift) & 0xFF, t = (target >> shift) & 0xFF;
            result |= uint32_t(s * alpha + t * (1 - alpha) + 0.5) << shift;
        }
        target = result;
    }

    void draw(const Layer* layer, const Palette& palette, int x = 0, int y = 0, double alpha = 1) {
        if (!layer) return;
        uint32_t table[128] = {};
        bool known[128] = {};
        for (int c = 0; c < palette.count; c++) {
            table[int(palette.colors[c].symbol)] = palette.colors[c].rgb;
            known[int(palette.colors[c].symbol)] = true;
        }
        for (int j = 0; j < layer->h; j++)
            for (int i = 0; i < layer->w; i++) {
                int symbol = layer->pixels[j * layer->w + i] & 127;
                if (known[symbol]) set(x + layer->x + i, y + layer->y + j, table[symbol], alpha);
            }
    }

    void mirror() {
        for (int row = 0; row < h; row++)
            std::reverse(pixels.begin() + row * w, pixels.begin() + (row + 1) * w);
    }
};

class Overlay {
public:
    HWND window = nullptr;

    void create() {
        window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                 L"DesktopRabbitSprite", L"DesktopRabbit", WS_POPUP, 0, 0, 1, 1,
                                 nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    }

    void show() { ShowWindow(window, SW_SHOWNOACTIVATE); }

    void place(double x, double y) {
        POINT p = {LONG(std::lround(x)), LONG(std::lround(y))};
        if (p.x == position.x && p.y == position.y) return;
        position = p;
        if (!key.empty()) SetWindowPos(window, nullptr, p.x, p.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    void paint(const std::vector<int>& newKey, int scale, const std::function<Canvas()>& render) {
        if (newKey == key) return;
        key = newKey;
        Canvas canvas = render();
        int w = canvas.w * scale, h = canvas.h * scale;
        HDC screen = GetDC(nullptr);
        if (w != width || h != height) {
            release();
            BITMAPINFO info = {};
            info.bmiHeader.biSize = sizeof(info.bmiHeader);
            info.bmiHeader.biWidth = w;
            info.bmiHeader.biHeight = -h;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;
            bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
            width = w;
            height = h;
        }
        if (bitmap) {
            auto* out = static_cast<uint32_t*>(bits);
            for (int row = 0; row < canvas.h; row++) {
                uint32_t* line = out + size_t(row * scale) * size_t(w);
                for (int column = 0; column < w; column++)
                    line[column] = canvas.pixels[size_t(row * canvas.w + column / scale)];
                for (int copy = 1; copy < scale; copy++) std::copy(line, line + w, line + copy * w);
            }
            HDC memory = CreateCompatibleDC(screen);
            HGDIOBJ previous = SelectObject(memory, bitmap);
            POINT source = {0, 0};
            SIZE extent = {w, h};
            BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            UpdateLayeredWindow(window, screen, &position, &extent, memory, &source, 0, &blend, ULW_ALPHA);
            SelectObject(memory, previous);
            DeleteDC(memory);
        }
        ReleaseDC(nullptr, screen);
    }

private:
    POINT position = {0, 0};
    std::vector<int> key;
    HBITMAP bitmap = nullptr;
    void* bits = nullptr;
    int width = 0, height = 0;

    void release() {
        if (bitmap) DeleteObject(bitmap);
        bitmap = nullptr;
        width = height = 0;
    }
};

enum class State { sit, happy, sleep, walk, run, held, fall, binky };
enum class Symbol { none, heart, z };

static HWND mainWindow;
constexpr UINT trayMessage = WM_APP + 1;

class Rabbit {
public:
    int breed = 0, size = 3;
    State state = State::sit;

    void start();
    void tick();
    void setBreed(int value);
    void setSize(int value);
    void returnToFloor();
    void call();
    void toggleSleep();
    void mouseDown();
    void mouseMove();
    void mouseUp(bool cancelled);

private:
    Overlay overlay;
    int dpi = 96, scale = 3;
    double x = 0, y = 0, stateTime = 0, stateLimit = 0;
    double targetX = 0, fallSpeed = 0, hop = 0, lastTick = 0, lastScreens = 0;
    bool facingRight = true, perched = false, runAfterLanding = false, turned = false;
    Symbol symbol = Symbol::none;
    double symbolProgress = 0;
    bool pressed = false, dragging = false;
    Point grabStart;
    double grabX = 0, grabY = 0;
    UINT interval = 0;

    double unit() const { return dpi / 96.0; }
    double width() const { return config::spriteW * scale; }
    double height() const { return config::spriteH * scale; }
    double center() const { return x + width() / 2; }
    const Screen& screen() const { return screenAt({center(), y + config::up * 10}); }
    double clampX(double value, const Area& area) const { return clamp(value, area.left, area.right - width()); }
    void updateScale() { scale = max(1, int(std::lround(size * dpi / 96.0))); }
    const Frame& pick(Anim anim, double fps) const;
    const Frame& currentFrame() const;
    void change(State newState, double limit = 0);
    void settle(const Area& area);
    void move(double dt, const Area& area);
    void next(const Area& area);
    void go(double target, State newState);
    void celebrate();
    void present();
    void schedule();
};

static Rabbit rabbit;

void Rabbit::start() {
    breed = int(clamp(loadSetting(L"Breed", 0), 0, breedCount - 1));
    size = loadSetting(L"Size", 3);
    if (size != 2 && size != 3 && size != 5) size = 3;
    refreshScreens();
    dpi = primaryScreen().dpi;
    updateScale();
    overlay.create();
    Area home = primaryScreen().area;
    x = (home.left + home.right) / 2 - width() / 2;
    y = home.floor + config::up * 70 * scale;
    lastTick = lastScreens = seconds();
    change(State::fall);
    present();
    overlay.show();
    schedule();
}

void Rabbit::setBreed(int value) {
    breed = value;
    saveSetting(L"Breed", breed);
    present();
}

void Rabbit::setSize(int value) {
    double middle = center();
    size = value;
    saveSetting(L"Size", size);
    updateScale();
    x = clampX(middle - width() / 2, screen().area);
    targetX = clampX(targetX, screen().area);
    present();
}

const Frame& Rabbit::pick(Anim anim, double fps) const {
    const Animation& a = breeds[breed].animations[int(anim)];
    return a.frames[int(stateTime * fps) % a.count];
}

const Frame& Rabbit::currentFrame() const {
    switch (state) {
    case State::walk:
    case State::run: return pick(hop > 0 ? Anim::air : Anim::crouch, 1);
    case State::binky: return pick(hop > 0 ? Anim::airHappy : Anim::crouch, 1);
    case State::sleep: return pick(Anim::sleep, 0.8);
    case State::happy: return pick(Anim::happy, 4);
    case State::held:
    case State::fall: return pick(Anim::held, 1);
    case State::sit: break;
    }
    return std::fmod(stateTime, 3.5) > 3.3 ? pick(Anim::blink, 1) : pick(Anim::sit, 1.2);
}

void Rabbit::change(State newState, double limit) {
    state = newState;
    stateTime = 0;
    stateLimit = limit;
    hop = 0;
    if (newState == State::fall) fallSpeed = 0;
    if (newState != State::happy) symbol = Symbol::none;
}

void Rabbit::settle(const Area& area) {
    x = clampX(x, area);
    double highest = area.ceiling - config::up * height();
    y = perched ? clamp(y, min(area.floor, highest), max(area.floor, highest)) : area.floor;
}

void Rabbit::move(double dt, const Area& area) {
    double cycle = state == State::run ? 0.36 : 0.62;
    double phase = std::fmod(stateTime, cycle) / cycle;
    bool airborne = phase > 0.28 && phase < 0.94;
    double t = (phase - 0.28) / 0.66;
    hop = airborne ? 36 * scale * t * (1 - t) : 0;
    double speed = (state == State::run ? config::runSpeed : config::walkSpeed) * unit() / 0.66;
    y = area.floor;
    double distance = targetX - x, step = airborne ? speed * dt : 0;
    if (std::abs(distance) > 1) facingRight = distance > 0;
    if (std::abs(distance) <= max(step, 1.0)) {
        x = targetX;
        if (!airborne) change(State::sit, randomBetween(3, 8));
    } else {
        x += distance > 0 ? step : -step;
    }
}

void Rabbit::tick() {
    double now = seconds(), dt = min(now - lastTick, 0.2);
    lastTick = now;
    stateTime += dt;
    readMouse();
    if (now - lastScreens > 1) {
        lastScreens = now;
        refreshScreens();
    }
    const Screen& current = screen();
    if (current.dpi != dpi && state == State::held) {
        dpi = current.dpi;
        updateScale();
    }
    Area here = current.area;

    switch (state) {
    case State::walk:
    case State::run:
        move(dt, here);
        break;
    case State::binky: {
        settle(here);
        double t = (std::fmod(stateTime, 0.85) - 0.2) / 0.65;
        bool wasUp = hop > 0;
        hop = t > 0 ? 120 * scale * t * (1 - t) : 0;
        if (t > 0.5 && !turned) {
            facingRight = !facingRight;
            turned = true;
        }
        if (wasUp && hop <= 0) turned = false;
        break;
    }
    case State::fall:
        fallSpeed += config::gravity * unit() * dt;
        y -= config::up * fallSpeed * dt;
        if ((y - here.floor) * config::up <= 0) {
            y = here.floor;
            x = clampX(x, here);
            change(State::sit, 2);
            if (runAfterLanding) {
                runAfterLanding = false;
                call();
            }
        }
        break;
    case State::sit: {
        settle(here);
        double dx = mousePosition().x - center();
        if (std::abs(dx) > width() / 2) facingRight = dx > 0;
        break;
    }
    case State::sleep:
        settle(here);
        symbol = Symbol::z;
        symbolProgress = std::fmod(stateTime, 2.5) / 2.5;
        break;
    case State::happy:
        settle(here);
        symbolProgress = min(stateTime / stateLimit, 1.0);
        break;
    case State::held:
        break;
    }

    if (stateLimit > 0 && stateTime > stateLimit) next(here);
    present();
    schedule();
}

void Rabbit::next(const Area& here) {
    if (pressed) {
        change(State::sit, 4);
        return;
    }
    int roll = rand() % 100;
    if (perched) {
        if (roll < 25) change(State::sleep, randomBetween(15, 40));
        else change(State::sit, randomBetween(5, 12));
    } else if (roll < 50) {
        go(randomBetween(here.left, here.right), State::walk);
    } else if (roll < 65) {
        turned = false;
        change(State::binky, 0.85 * (1 + rand() % 2) - 0.02);
    } else if (roll < 80) {
        change(State::sleep, randomBetween(15, 40));
    } else {
        change(State::sit, randomBetween(3, 8));
    }
}

void Rabbit::go(double target, State newState) {
    targetX = clampX(target, screen().area);
    change(newState);
}

void Rabbit::celebrate() {
    change(State::happy, 1.6);
    symbol = Symbol::heart;
    symbolProgress = 0;
}

void Rabbit::returnToFloor() {
    if (!perched) return;
    perched = false;
    change(State::fall);
}

void Rabbit::call() {
    if (state == State::fall || perched) {
        runAfterLanding = true;
        returnToFloor();
        return;
    }
    go(readMouse().x - width() / 2, State::run);
}

void Rabbit::toggleSleep() {
    if (state == State::fall) return;
    if (state == State::sleep) change(State::sit, 4); else change(State::sleep, 600);
}

void Rabbit::mouseDown() {
    Point mouse = readMouse();
    grabStart = mouse;
    grabX = mouse.x - x;
    grabY = mouse.y - y;
    pressed = true;
    dragging = false;
    if (state == State::walk || state == State::run) change(State::sit, 4);
    SetCapture(overlay.window);
}

void Rabbit::mouseMove() {
    if (!pressed) return;
    Point mouse = readMouse();
    if (!dragging) {
        if (std::hypot(mouse.x - grabStart.x, mouse.y - grabStart.y) < 5 * unit()) return;
        dragging = true;
        runAfterLanding = false;
        change(State::held);
    }
    x = mouse.x - grabX;
    y = mouse.y - grabY;
    present();
}

void Rabbit::mouseUp(bool cancelled) {
    if (!pressed) return;
    pressed = false;
    if (!cancelled) ReleaseCapture();
    if (dragging) {
        perched = (y - screen().area.floor) * config::up > config::snapDistance * unit();
        if (perched) change(State::sit, 6); else change(State::fall);
    } else if (!cancelled && state != State::fall) {
        celebrate();
    }
    dragging = false;
}

void Rabbit::present() {
    const Frame& frame = currentFrame();
    int s = scale, step = symbol == Symbol::none ? -1 : int(symbolProgress * 16);
    int id = int(&frame - breeds[breed].animations[0].frames);
    overlay.place(x - config::padX * s, y - (config::spriteH + config::padTop) * s + config::up * hop);
    overlay.paint({id, breed, facingRight, step, int(symbol), s}, s, [&] {
        Canvas canvas(config::spriteW + config::padX * 2, config::spriteH + config::padTop, config::padX, config::padTop);
        canvas.draw(frame.body, breeds[breed].palette);
        if (!facingRight) canvas.mirror();
        if (symbol != Symbol::none) {
            int centerX = facingRight ? frame.headX : config::spriteW - 1 - frame.headX;
            double p = step / 16.0;
            canvas.draw(symbol == Symbol::heart ? &heartLayer : &sleepLayer, {symbolColors, 3}, centerX,
                        frame.body->y - 1 - int(p * 8), 1 - p);
        }
        return canvas;
    });
}

void Rabbit::schedule() {
    bool still = state == State::sit || state == State::sleep || state == State::held;
    UINT wanted = still ? 100 : state == State::happy ? 33 : 15;
    if (wanted == interval) return;
    interval = wanted;
    SetTimer(mainWindow, 1, interval, nullptr);
}

class Panel {
public:
    HWND window = nullptr;
    double closedAt = -10;

    void open(bool atCursor);
    void close();
    void refresh() { if (window) draw(); }
    void click(int px, int py);

private:
    struct Hot { double x, y, w, h; std::function<void()> action; };
    static constexpr double width = 400, height = 662, margin = 16;
    ULONG_PTR token = 0;
    Gdiplus::Graphics* g = nullptr;
    std::vector<Hot> hots;
    double dpiScale = 1;
    POINT anchor = {0, 0};
    bool fromCursor = false;

    static constexpr uint32_t ink = 0x3B3340, muted = 0x66726D, paper = 0xFBFAF7, tile = 0xF0F4F1,
                              control = 0xE3E9E5, accent = 0xD8517F, accentSoft = 0xFDEFF4, accentInk = 0xA52D58;

    static Gdiplus::Color color(uint32_t rgb, double alpha = 1) {
        return Gdiplus::Color(BYTE(alpha * 255), BYTE(rgb >> 16), BYTE(rgb >> 8), BYTE(rgb));
    }
    static void roundPath(Gdiplus::GraphicsPath& path, double x, double y, double w, double h, double r);
    void box(double x, double y, double w, double h, double r, uint32_t fill, double alpha = 1);
    void outline(double x, double y, double w, double h, double r, uint32_t stroke);
    void text(const std::wstring& value, double x, double y, double w, double h, double size, bool bold,
              uint32_t tint, int align = 0);
    void button(const wchar_t* label, double x, double y, double w, std::function<void()> action);
    void thumbnail(int breed, double x, double y, double w, double h, double size);
    void hot(double x, double y, double w, double h, std::function<void()> action) { hots.push_back({x, y, w, h, action}); }
    void drawPage();
    void draw();
};

static Panel panel;

void Panel::roundPath(Gdiplus::GraphicsPath& path, double x, double y, double w, double h, double r) {
    using Gdiplus::REAL;
    REAL d = REAL(r * 2);
    path.AddArc(REAL(x), REAL(y), d, d, 180, 90);
    path.AddArc(REAL(x + w) - d, REAL(y), d, d, 270, 90);
    path.AddArc(REAL(x + w) - d, REAL(y + h) - d, d, d, 0, 90);
    path.AddArc(REAL(x), REAL(y + h) - d, d, d, 90, 90);
    path.CloseFigure();
}

void Panel::box(double x, double y, double w, double h, double r, uint32_t fill, double alpha) {
    Gdiplus::GraphicsPath path;
    roundPath(path, x, y, w, h, r);
    Gdiplus::SolidBrush brush(color(fill, alpha));
    g->FillPath(&brush, &path);
}

void Panel::outline(double x, double y, double w, double h, double r, uint32_t stroke) {
    Gdiplus::GraphicsPath path;
    roundPath(path, x + 1, y + 1, w - 2, h - 2, r - 1);
    Gdiplus::Pen pen(color(stroke), 2);
    g->DrawPath(&pen, &path);
}

void Panel::text(const std::wstring& value, double x, double y, double w, double h, double size, bool bold,
                 uint32_t tint, int align) {
    using Gdiplus::REAL;
    Gdiplus::FontFamily family(L"Segoe UI");
    const Gdiplus::FontFamily* chosen = family.IsAvailable() ? &family : Gdiplus::FontFamily::GenericSansSerif();
    Gdiplus::Font font(chosen, REAL(size), bold ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::StringFormat format(Gdiplus::StringFormat::GenericTypographic());
    format.SetAlignment(align == 0 ? Gdiplus::StringAlignmentNear
                                   : align == 1 ? Gdiplus::StringAlignmentCenter : Gdiplus::StringAlignmentFar);
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap | Gdiplus::StringFormatFlagsNoClip);
    Gdiplus::SolidBrush brush(color(tint));
    g->DrawString(value.c_str(), -1, &font, Gdiplus::RectF(REAL(x), REAL(y), REAL(w), REAL(h)), &format, &brush);
}

void Panel::button(const wchar_t* label, double x, double y, double w, std::function<void()> action) {
    box(x, y, w, 40, 11, control);
    text(label, x, y, w, 40, 14, true, ink, 1);
    hot(x, y, w, 40, action);
}

void Panel::thumbnail(int breed, double x, double y, double w, double h, double size) {
    const Layer* body = breeds[breed].animations[int(Anim::sit)].frames[0].body;
    Canvas canvas(body->w, body->h, -body->x, -body->y);
    canvas.draw(body, breeds[breed].palette);
    double s = max(1.0, std::floor(size * dpiScale + 0.01)) / dpiScale;
    while (s * dpiScale > 1.5 && (body->w * s > w || body->h * s > h)) s -= 1 / dpiScale;
    double dw = body->w * s, dh = body->h * s;
    double dx = std::round((x + (w - dw) / 2) * dpiScale) / dpiScale;
    double dy = std::round((y + h - dh) * dpiScale) / dpiScale;
    Gdiplus::Bitmap image(canvas.w, canvas.h, canvas.w * 4, PixelFormat32bppPARGB,
                          reinterpret_cast<BYTE*>(canvas.pixels.data()));
    g->DrawImage(&image, Gdiplus::RectF(float(dx), float(dy), float(dw), float(dh)), 0, 0,
                 float(canvas.w), float(canvas.h), Gdiplus::UnitPixel);
}

void Panel::drawPage() {
    text(L"DesktopRabbit", 20, 18, 300, 36, 22, true, ink);
    box(20, 66, 360, 154, 14, 0x95A9A2);
    g->SetClip(Gdiplus::RectF(20, 60, 360, 134));
    box(20, 66, 360, 154, 14, 0xD3E0D8);
    g->ResetClip();
    thumbnail(rabbit.breed, 40, 70, 320, 124, 3);

    text(L"Breed", 20, 230, 200, 18, 13, true, muted);
    for (int i = 0; i < breedCount; i++) {
        double x = 20 + (i % 3) * 122, y = 252 + (i / 3) * 108;
        bool selected = i == rabbit.breed;
        box(x, y, 116, 102, 11, selected ? accentSoft : tile);
        if (selected) outline(x, y, 116, 102, 11, accent);
        thumbnail(i, x + 2, y + 1, 112, 81, 2);
        text(breeds[i].name, x, y + 82, 116, 16, 11, selected, selected ? accentInk : muted, 1);
        hot(x, y, 116, 102, [i] { rabbit.setBreed(i); });
    }

    text(L"Size", 20, 472, 200, 20, 13, true, muted);
    box(20, 496, 360, 40, 11, control);
    const int sizes[] = {2, 3, 5};
    const wchar_t* names[] = {L"Small", L"Medium", L"Large"};
    for (int i = 0; i < 3; i++) {
        double left = 23 + i * 118;
        bool selected = rabbit.size == sizes[i];
        if (selected) box(left, 499, 118, 34, 9, 0xFFFFFF);
        text(names[i], left, 499, 118, 34, 14, selected, ink, 1);
        int size = sizes[i];
        hot(left, 496, 118, 40, [size] { rabbit.setSize(size); });
    }
    button(rabbit.state == State::sleep ? L"Wake up" : L"Sleep", 20, 554, 176, [] { rabbit.toggleSleep(); });
    button(L"Call", 204, 554, 176, [] { rabbit.call(); });
    button(L"Return to taskbar", 20, 602, 212, [] { rabbit.returnToFloor(); });
    button(L"Quit", 240, 602, 140, [] { PostMessageW(mainWindow, WM_CLOSE, 0, 0); });
}

void Panel::draw() {
    int w = int((width + margin * 2) * dpiScale), h = int((height + margin * 2) * dpiScale);
    HDC screen = GetDC(nullptr), memory = CreateCompatibleDC(screen);
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = w;
    info.bmiHeader.biHeight = -h;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    hots.clear();
    {
        Gdiplus::Bitmap surface(w, h, w * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits));
        Gdiplus::Graphics graphics(&surface);
        g = &graphics;
        g->SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g->SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        g->SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);
        g->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        g->Clear(Gdiplus::Color(0, 0, 0, 0));
        g->ScaleTransform(float(dpiScale), float(dpiScale));
        g->TranslateTransform(float(margin), float(margin));
        for (int i = 8; i > 0; i--) box(-i, 3 - i, width + i * 2, height + i * 2, 18 + i, 0x2C3F38, 0.022);
        box(0, 0, width, height, 18, paper);
        drawPage();
        g = nullptr;
    }
    RECT work;
    MONITORINFO monitor = {};
    monitor.cbSize = sizeof(monitor);
    GetMonitorInfoW(MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST), &monitor);
    work = monitor.rcWork;
    double edge = margin * dpiScale - 10 * dpiScale;
    double px = anchor.x - w / 2.0, py = fromCursor ? anchor.y - h : work.bottom - h + edge;
    px = clamp(px, work.left - edge, work.right - w + edge);
    py = clamp(py, work.top - edge, work.bottom - h + edge);
    POINT destination = {LONG(px), LONG(py)}, source = {0, 0};
    SIZE extent = {w, h};
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    HGDIOBJ previous = SelectObject(memory, bitmap);
    UpdateLayeredWindow(window, screen, &destination, &extent, memory, &source, 0, &blend, ULW_ALPHA);
    SelectObject(memory, previous);
    DeleteObject(bitmap);
    DeleteDC(memory);
    ReleaseDC(nullptr, screen);
}

void Panel::open(bool atCursor) {
    if (!window) {
        Gdiplus::GdiplusStartupInput input;
        if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok) return;
        window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"DesktopRabbitPanel", L"DesktopRabbit",
                                 WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    }
    fromCursor = atCursor;
    GetCursorPos(&anchor);
    dpiScale = monitorDpi(MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST)) / 96.0;
    draw();
    ShowWindow(window, SW_SHOW);
    SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    SetForegroundWindow(window);
}

void Panel::close() {
    if (!window) return;
    HWND closing = window;
    window = nullptr;
    closedAt = seconds();
    hots.clear();
    hots.shrink_to_fit();
    DestroyWindow(closing);
    Gdiplus::GdiplusShutdown(token);
}

void Panel::click(int px, int py) {
    double x = px / dpiScale - margin, y = py / dpiScale - margin;
    for (Hot& h : hots) {
        if (x < h.x || y < h.y || x >= h.x + h.w || y >= h.y + h.h) continue;
        auto action = h.action;
        action();
        refresh();
        return;
    }
}

static LRESULT CALLBACK panelProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_LBUTTONUP:
        panel.click(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(wParam) == WA_INACTIVE) panel.close();
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) panel.close();
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

static LRESULT CALLBACK spriteProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_LBUTTONDOWN: rabbit.mouseDown(); return 0;
    case WM_MOUSEMOVE: rabbit.mouseMove(); return 0;
    case WM_LBUTTONUP: rabbit.mouseUp(false); return 0;
    case WM_CAPTURECHANGED: rabbit.mouseUp(true); return 0;
    case WM_RBUTTONUP: panel.open(true); return 0;
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

static void trayIcon(DWORD action) {
    NOTIFYICONDATAW data = {};
    data.cbSize = sizeof(data);
    data.hWnd = mainWindow;
    data.uID = 1;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    data.uCallbackMessage = trayMessage;
    data.hIcon = static_cast<HICON>(LoadImageW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1), IMAGE_ICON,
                                               GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED));
    lstrcpyW(data.szTip, L"DesktopRabbit");
    Shell_NotifyIconW(action, &data);
}

static LRESULT CALLBACK mainProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    static const UINT taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    if (message == taskbarCreated) {
        trayIcon(NIM_ADD);
        return 0;
    }
    switch (message) {
    case WM_TIMER:
        rabbit.tick();
        return 0;
    case trayMessage:
        if (LOWORD(lParam) == WM_LBUTTONUP || LOWORD(lParam) == WM_RBUTTONUP) {
            if (panel.window) panel.close();
            else if (seconds() - panel.closedAt > 0.3) panel.open(false);
        }
        return 0;
    case WM_CLOSE:
        panel.close();
        DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        trayIcon(NIM_DELETE);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

static void registerClass(const wchar_t* name, WNDPROC procedure, LPCWSTR cursor) {
    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = procedure;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.lpszClassName = name;
    windowClass.hCursor = LoadCursorW(nullptr, cursor);
    RegisterClassW(&windowClass);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    CreateMutexW(nullptr, TRUE, L"DesktopRabbitSingleInstance");
    if (GetLastError() == ERROR_ALREADY_EXISTS) return 0;
    srand(unsigned(time(nullptr)));
    registerClass(L"DesktopRabbit", mainProc, MAKEINTRESOURCEW(32512));
    registerClass(L"DesktopRabbitSprite", spriteProc, MAKEINTRESOURCEW(32649));
    registerClass(L"DesktopRabbitPanel", panelProc, MAKEINTRESOURCEW(32512));
    mainWindow = CreateWindowExW(WS_EX_TOOLWINDOW, L"DesktopRabbit", L"DesktopRabbit", WS_POPUP, 0, 0, 0, 0,
                                 nullptr, nullptr, instance, nullptr);
    if (!mainWindow) return 1;
    rabbit.start();
    trayIcon(NIM_ADD);
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return 0;
}

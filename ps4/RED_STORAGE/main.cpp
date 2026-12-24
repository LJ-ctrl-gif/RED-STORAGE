#include <SDL2/SDL.h>
#include <sys/statvfs.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>

namespace {
constexpr int kWidth = 1920;
constexpr int kHeight = 1080;
constexpr std::uint64_t kTb = 1000000000000ULL;

struct Color { Uint8 r, g, b, a; };
const Color kBlack{5, 5, 7, 255};
const Color kPanel{18, 18, 23, 255};
const Color kPanel2{27, 27, 34, 255};
const Color kRed{255, 35, 65, 255};
const Color kWhite{240, 240, 245, 255};
const Color kMuted{145, 148, 158, 255};
const Color kGreen{95, 220, 150, 255};

enum class Screen { Dashboard, Profile, Calculator, About };

struct StorageReading {
    bool valid = false;
    std::string path = "No readable candidate";
    std::uint64_t total = 0;
    std::uint64_t available = 0;
};

Screen screen = Screen::Dashboard;
int menuIndex = 0;
int profileField = 0;
long double profileTotalTb = 1.0L;
long double profileFreeTb = 0.5L;
bool profileSavedThisSession = false;
bool profilePersistenceReady = false;
std::string profileFilePath;
long double gameSizeGb = 50.0L;
int gameCount = 1;
bool estimateReady = false;
bool running = true;
long double estimatedTb = 0.0L;
StorageReading storage;
SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;
SDL_Joystick* controller = nullptr;

void set_color(Color c) { SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a); }

void fill_rect(int x, int y, int w, int h, Color c) {
    SDL_Rect rect{x, y, w, h};
    set_color(c);
    SDL_RenderFillRect(renderer, &rect);
}

void outline_rect(int x, int y, int w, int h, Color c, int thickness = 3) {
    fill_rect(x, y, w, thickness, c);
    fill_rect(x, y + h - thickness, w, thickness, c);
    fill_rect(x, y, thickness, h, c);
    fill_rect(x + w - thickness, y, thickness, h, c);
}

const Uint8* glyph(char ch) {
    static const Uint8 blank[7] = {0,0,0,0,0,0,0};
    static const Uint8 A[7] = {14,17,17,31,17,17,17};
    static const Uint8 B[7] = {30,17,17,30,17,17,30};
    static const Uint8 C[7] = {14,17,16,16,16,17,14};
    static const Uint8 D[7] = {30,17,17,17,17,17,30};
    static const Uint8 E[7] = {31,16,16,30,16,16,31};
    static const Uint8 F[7] = {31,16,16,30,16,16,16};
    static const Uint8 G[7] = {14,17,16,23,17,17,15};
    static const Uint8 H[7] = {17,17,17,31,17,17,17};
    static const Uint8 I[7] = {14,4,4,4,4,4,14};
    static const Uint8 J[7] = {7,2,2,2,18,18,12};
    static const Uint8 K[7] = {17,18,20,24,20,18,17};
    static const Uint8 L[7] = {16,16,16,16,16,16,31};
    static const Uint8 M[7] = {17,27,21,21,17,17,17};
    static const Uint8 N[7] = {17,25,21,19,17,17,17};
    static const Uint8 O[7] = {14,17,17,17,17,17,14};
    static const Uint8 P[7] = {30,17,17,30,16,16,16};
    static const Uint8 Q[7] = {14,17,17,17,21,18,13};
    static const Uint8 R[7] = {30,17,17,30,20,18,17};
    static const Uint8 S[7] = {15,16,16,14,1,1,30};
    static const Uint8 T[7] = {31,4,4,4,4,4,4};
    static const Uint8 U[7] = {17,17,17,17,17,17,14};
    static const Uint8 V[7] = {17,17,17,17,17,10,4};
    static const Uint8 W[7] = {17,17,17,21,21,21,10};
    static const Uint8 X[7] = {17,17,10,4,10,17,17};
    static const Uint8 Y[7] = {17,17,10,4,4,4,4};
    static const Uint8 Z[7] = {31,1,2,4,8,16,31};
    static const Uint8 D0[7] = {14,17,19,21,25,17,14};
    static const Uint8 D1[7] = {4,12,4,4,4,4,14};
    static const Uint8 D2[7] = {14,17,1,2,4,8,31};
    static const Uint8 D3[7] = {30,1,1,14,1,1,30};
    static const Uint8 D4[7] = {2,6,10,18,31,2,2};
    static const Uint8 D5[7] = {31,16,16,30,1,1,30};
    static const Uint8 D6[7] = {14,16,16,30,17,17,14};
    static const Uint8 D7[7] = {31,1,2,4,8,8,8};
    static const Uint8 D8[7] = {14,17,17,14,17,17,14};
    static const Uint8 D9[7] = {14,17,17,15,1,1,14};
    static const Uint8 DASH[7] = {0,0,0,31,0,0,0};
    static const Uint8 DOT[7] = {0,0,0,0,0,12,12};
    static const Uint8 COLON[7] = {0,12,12,0,12,12,0};
    static const Uint8 SLASH[7] = {1,2,2,4,8,8,16};
    static const Uint8 PERCENT[7] = {17,2,4,8,16,17,0};
    static const Uint8 PLUS[7] = {0,4,4,31,4,4,0};
    static const Uint8 QUESTION[7] = {14,17,1,2,4,0,4};
    static const Uint8 EXCL[7] = {4,4,4,4,4,0,4};
    static const Uint8 UNDERSCORE[7] = {0,0,0,0,0,0,31};
    static const Uint8 OPEN[7] = {2,4,8,8,8,4,2};
    static const Uint8 CLOSE[7] = {8,4,2,2,2,4,8};
    switch (ch) {
        case 'A': return A; case 'B': return B; case 'C': return C; case 'D': return D;
        case 'E': return E; case 'F': return F; case 'G': return G; case 'H': return H;
        case 'I': return I; case 'J': return J; case 'K': return K; case 'L': return L;
        case 'M': return M; case 'N': return N; case 'O': return O; case 'P': return P;
        case 'Q': return Q; case 'R': return R; case 'S': return S; case 'T': return T;
        case 'U': return U; case 'V': return V; case 'W': return W; case 'X': return X;
        case 'Y': return Y; case 'Z': return Z;
        case '0': return D0; case '1': return D1; case '2': return D2; case '3': return D3;
        case '4': return D4; case '5': return D5; case '6': return D6; case '7': return D7;
        case '8': return D8; case '9': return D9;
        case '-': return DASH; case '.': return DOT; case ':': return COLON; case '/': return SLASH;
        case '%': return PERCENT; case '+': return PLUS; case '?': return QUESTION; case '!': return EXCL;
        case '_': return UNDERSCORE; case '(': return OPEN; case ')': return CLOSE;
        default: return blank;
    }
}

void draw_text(int x, int y, const std::string& value, Color color, int scale = 3) {
    set_color(color);
    int cursor = x;
    for (char raw : value) {
        const char ch = raw >= 'a' && raw <= 'z' ? static_cast<char>(raw - 32) : raw;
        const Uint8* rows = glyph(ch);
        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 5; ++col) {
                if ((rows[row] & (1u << (4 - col))) != 0) {
                    SDL_Rect pixel{cursor + col * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
        cursor += 6 * scale;
    }
}

std::string fixed_value(long double value, int decimals = 2) {
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.*Lf", decimals, value);
    return buffer;
}


bool load_profile() {
    char* base = SDL_GetPrefPath("LJ-ctrl-gif", "RED-STORAGE");
    if (!base) return false;
    profileFilePath = std::string(base) + "profile.ini";
    SDL_free(base);
    std::ifstream input(profileFilePath.c_str());
    if (!input) return true; // First launch: defaults are valid.
    long double total = 1.0L, free = 0.5L;
    if (!(input >> total >> free) || total <= 0.0L || free < 0.0L ||
        free > total || total > 1000.0L) return false;
    profileTotalTb = total;
    profileFreeTb = free;
    return true;
}

bool save_profile() {
    if (profileFilePath.empty() || profileTotalTb <= 0.0L ||
        profileFreeTb < 0.0L || profileFreeTb > profileTotalTb ||
        profileTotalTb > 1000.0L) return false;
    const std::string temporary = profileFilePath + ".tmp";
    {
        std::ofstream output(temporary.c_str(), std::ios::trunc);
        if (!output) return false;
        output.precision(12);
        output << profileTotalTb << " " << profileFreeTb << "\n";
        if (!output.good()) return false;
    }
    if (std::rename(temporary.c_str(), profileFilePath.c_str()) != 0) {
        std::remove(temporary.c_str());
        return false;
    }
    return true;
}

StorageReading read_storage() {
    const char* candidates[] = {"/user", "/data", "/"};
    for (const char* path : candidates) {
        struct statvfs info {};
        if (statvfs(path, &info) == 0) {
            StorageReading result;
            result.valid = true;
            result.path = path;
            const std::uint64_t blockSize = info.f_frsize != 0 ? static_cast<std::uint64_t>(info.f_frsize)
                                                               : static_cast<std::uint64_t>(info.f_bsize);
            result.total = static_cast<std::uint64_t>(info.f_blocks) * blockSize;
            result.available = static_cast<std::uint64_t>(info.f_bavail) * blockSize;
            return result;
        }
    }
    return {};
}

void draw_card(int x, int y, int w, int h, const std::string& label, const std::string& value) {
    fill_rect(x, y, w, h, kPanel);
    outline_rect(x, y, w, h, kPanel2, 2);
    fill_rect(x, y, 7, h, kRed);
    draw_text(x + 32, y + 28, label, kMuted, 3);
    draw_text(x + 32, y + 86, value, kWhite, 5);
}

void draw_shell(const std::string& page) {
    fill_rect(0, 0, kWidth, kHeight, kBlack);
    fill_rect(0, 0, kWidth, 9, kRed);
    draw_text(92, 54, "RED", kWhite, 7);
    draw_text(92 + 6 * 7 * 3, 54, "STORAGE", kRed, 7);
    draw_text(96, 142, page, kMuted, 3);
    fill_rect(96, 190, 1728, 2, kPanel2);
    draw_text(96, 1010, "CROSS SELECT   CIRCLE BACK   OPTIONS DASHBOARD", kMuted, 2);
}

void draw_dashboard() {
    draw_shell("PS4 STORAGE DASHBOARD");
    if (storage.valid) {
        const long double total = static_cast<long double>(storage.total) / kTb;
        const long double free = static_cast<long double>(storage.available) / kTb;
        const long double used = total > 0 ? total - free : 0;
        draw_card(96, 238, 520, 190, "FILESYSTEM TOTAL", fixed_value(total) + " TB");
        draw_card(650, 238, 520, 190, "AVAILABLE", fixed_value(free) + " TB");
        draw_card(1204, 238, 620, 190, "USED (ESTIMATE)", fixed_value(used) + " TB");
        const long double usedPercent = total > 0.0L ? (used / total) * 100.0L : 0.0L;
        draw_text(1236, 372, fixed_value(usedPercent, 1) + "% USED", kRed, 3);
        draw_text(112, 488, "PROBE PATH: " + storage.path, kWhite, 3);
        draw_text(112, 548, "SOURCE NOT VERIFIED FOR PS4 INTERNAL STORAGE", kRed, 3);
        draw_text(112, 606, "COMPARE WITH PS4 SETTINGS BEFORE TRUSTING THESE VALUES", kMuted, 2);
        draw_text(112, 660, controller ? "CONTROLLER READY" : "NO CONTROLLER DETECTED", controller ? kGreen : kRed, 2);
    } else {
        draw_card(96, 238, 1728, 190, "FILESYSTEM READING", "UNAVAILABLE");
        draw_text(112, 488, "NO CANDIDATE MOUNT COULD BE READ", kRed, 3);
    }
    const char* items[] = {"STORAGE OVERVIEW", "EDIT DISPLAY PROFILE", "GAME SIZE CALCULATOR", "ABOUT / LIMITATIONS"};
    for (int i = 0; i < 4; ++i) {
        const int x = 96 + i * 438;
        const bool active = i == menuIndex;
        fill_rect(x, 720, 410, 150, active ? kPanel2 : kPanel);
        outline_rect(x, 720, 410, 150, active ? kRed : kPanel2, active ? 5 : 2);
        draw_text(x + 24, 776, items[i], active ? kWhite : kMuted, 2);
    }
}

void draw_profile() {
    draw_shell("EDITABLE DISPLAY PROFILE");
    draw_text(112, 250, "PROFILE VALUES ARE APP-ONLY - THEY DO NOT CHANGE PS4 SETTINGS", kRed, 3);
    draw_card(112, 340, 760, 190, "CUSTOM TOTAL CAPACITY", fixed_value(profileTotalTb) + " TB");
    draw_card(940, 340, 760, 190, "CUSTOM FREE SPACE", fixed_value(profileFreeTb) + " TB");
    outline_rect(profileField == 0 ? 112 : 940, 340, 760, 190, kRed, 6);
    draw_text(120, 610, "LEFT / RIGHT CHOOSE FIELD", kWhite, 3);
    draw_text(120, 666, "UP / DOWN CHANGE BY 0.1 TB", kWhite, 3);
    draw_text(120, 722, "CROSS SAVE FOR THIS SESSION", kWhite, 3);
    draw_text(120, 778, profileSavedThisSession ? "PROFILE SAVED" : "CHANGES NOT SAVED", profileSavedThisSession ? kGreen : kMuted, 3);
    draw_text(120, 842, profilePersistenceReady ? "PROFILE FILE: APP PREFERENCE DIRECTORY" : "PROFILE STORAGE UNAVAILABLE - SESSION ONLY", profilePersistenceReady ? kGreen : kRed, 2);
}

void draw_calculator() {
    draw_shell("GAME SIZE CALCULATOR");
    draw_card(112, 280, 760, 190, "GAME SIZE", fixed_value(gameSizeGb, 0) + " GB");
    draw_card(940, 280, 760, 190, "NUMBER OF GAMES", std::to_string(gameCount));
    draw_text(120, 560, "UP / DOWN: GAME SIZE +/- 5 GB", kWhite, 3);
    draw_text(120, 616, "LEFT / RIGHT: GAME COUNT", kWhite, 3);
    if (estimateReady) {
        draw_card(112, 710, 760, 160, "ESTIMATED REQUIRED", fixed_value(estimatedTb, 3) + " TB");
        if (storage.valid) {
            const long double freeTb = static_cast<long double>(storage.available) / kTb;
            draw_text(940, 770, estimatedTb <= freeTb ? "ESTIMATE FITS READING" : "ESTIMATE EXCEEDS READING", estimatedTb <= freeTb ? kGreen : kRed, 3);
        }
    } else {
        draw_text(120, 770, "PRESS CROSS TO CALCULATE", kRed, 3);
    }
    draw_text(120, 900, "ESTIMATES EXCLUDE UPDATES DLC AND TEMPORARY INSTALL SPACE", kMuted, 2);
}

void draw_about() {
    draw_shell("ABOUT / LIMITATIONS");
    draw_text(120, 270, "RED//STORAGE PS4 UI PROTOTYPE", kWhite, 4);
    draw_text(120, 360, "READ-ONLY FILESYSTEM PROBE", kGreen, 3);
    draw_text(120, 430, "MOUNT PATHS ARE CANDIDATES - NOT HARDWARE VERIFIED", kRed, 3);
    draw_text(120, 500, "PROFILE EDITS NEVER MODIFY CONSOLE STORAGE CAPACITY", kWhite, 3);
    draw_text(120, 570, "NO GAME OR SYSTEM FILES ARE DELETED", kWhite, 3);
    draw_text(120, 640, "CONTROLLER MAPPING FOLLOWS OPENORBIS SDL2 SAMPLE", kMuted, 2);
    draw_text(120, 710, "VERIFY INPUT AND STORAGE READINGS ON TARGET PS4", kMuted, 2);
}

void render() {
    switch (screen) {
        case Screen::Dashboard: draw_dashboard(); break;
        case Screen::Profile: draw_profile(); break;
        case Screen::Calculator: draw_calculator(); break;
        case Screen::About: draw_about(); break;
    }
    SDL_RenderPresent(renderer);
    SDL_UpdateWindowSurface(window);
}

void navigate(int button) {
    if (button == 9) { running = false; return; }
    if (screen == Screen::Dashboard) {
        if (button == 15) menuIndex = (menuIndex + 3) % 4;
        if (button == 16) menuIndex = (menuIndex + 1) % 4;
        if (button == 0) {
            if (menuIndex == 0) { storage = read_storage(); }
            if (menuIndex == 1) screen = Screen::Profile;
            if (menuIndex == 2) { screen = Screen::Calculator; estimateReady = false; }
            if (menuIndex == 3) screen = Screen::About;
        }
        return;
    }
    if (button == 1) { screen = Screen::Dashboard; return; }
    if (screen == Screen::Profile) {
        if (button == 15 || button == 16) profileField = 1 - profileField;
        if (button == 13 || button == 14) {
            long double& value = profileField == 0 ? profileTotalTb : profileFreeTb;
            value += button == 13 ? 0.1L : -0.1L;
            if (value < 0.0L) value = 0.0L;\n            if (value > 1000.0L) value = 1000.0L;
            if (profileFreeTb > profileTotalTb) {
                if (profileField == 0) profileFreeTb = profileTotalTb;
                else profileTotalTb = profileFreeTb;
            }
            profileSavedThisSession = false;
        }
        if (button == 0) profileSavedThisSession = save_profile();
    } else if (screen == Screen::Calculator) {
        if (button == 13) gameSizeGb += 5.0L;
        if (button == 14 && gameSizeGb > 5.0L) gameSizeGb -= 5.0L;
        if (button == 15 && gameCount > 1) --gameCount;
        if (button == 16 && gameCount < 999) ++gameCount;
        if (button == 0) {
            estimatedTb = (gameSizeGb * static_cast<long double>(gameCount)) / 1000.0L;
            estimateReady = true;
        }
    }
}

void handle_events() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) { running = false; continue; }
        if (event.type == SDL_JOYBUTTONDOWN) navigate(static_cast<int>(event.jbutton.button));
    }
}
} // namespace

int main(int, char**) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) != 0) return 1;
    SDL_JoystickEventState(SDL_ENABLE);
    window = SDL_CreateWindow("RED//STORAGE", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                              kWidth, kHeight, SDL_WINDOW_SHOWN);
    if (!window) { SDL_Quit(); return 2; }
    renderer = SDL_CreateSoftwareRenderer(SDL_GetWindowSurface(window));
    if (!renderer) { SDL_DestroyWindow(window); SDL_Quit(); return 3; }
    if (SDL_NumJoysticks() > 0) controller = SDL_JoystickOpen(0);
    storage = read_storage();

    while (running) {
        handle_events();
        set_color(kBlack);
        SDL_RenderClear(renderer);
        render();
        SDL_Delay(16);
    }

    if (controller) SDL_JoystickClose(controller);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

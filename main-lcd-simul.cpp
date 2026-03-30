#include "lcd_lib.h"
#include "graph_class.hpp"
#include <opencv2/opencv.hpp>
#include <stdio.h>
#include <cstdlib>
#include <cstring>
#include <string>
#include <cctype>
#include <map>
#include <chrono>

std::map<std::string, std::chrono::steady_clock::time_point> active_keys;

static std::string find_doom_window_id() {
    FILE* p = popen("DISPLAY=:99 xdotool search --onlyvisible --name 'Chocolate Doom' | tail -n1", "r");
    if (!p) return "";

    char buf[128] = {0};
    std::string out;
    if (fgets(buf, sizeof(buf), p)) out = buf;
    pclose(p);

    while (!out.empty() && (out.back() == '\n' || out.back() == '\r' || out.back() == ' ' || out.back() == '\t')) {
        out.pop_back();
    }
    return out;
}

static bool focus_doom_window(const std::string& window_id) {
    if (window_id.empty()) return false;
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "DISPLAY=:99 xdotool windowactivate %s >/dev/null 2>&1", window_id.c_str());
    return system(cmd) == 0;
}

static bool send_keydown(const std::string& window_id, const char* key_name) {
    if (!key_name || !*key_name) return false;
    char cmd[512];
    if (!window_id.empty()) focus_doom_window(window_id);
    snprintf(cmd, sizeof(cmd), "DISPLAY=:99 xdotool keydown %s >/dev/null 2>&1 &", key_name);
    return system(cmd) == 0;
}

static bool send_keyup(const char* key_name) {
    if (!key_name || !*key_name) return false;
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "DISPLAY=:99 xdotool keyup %s >/dev/null 2>&1 &", key_name);
    return system(cmd) == 0;
}

static void release_stale_keys() {
    auto now = std::chrono::steady_clock::now();
    for (auto it = active_keys.begin(); it != active_keys.end(); ) {
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - it->second).count() > 60) {
            send_keyup(it->first.c_str());
            it = active_keys.erase(it);
        } else {
            ++it;
        }
    }
}

static const char* map_input(int raw_key) {
    if (raw_key < 0) return nullptr;

    int low8 = raw_key & 0xFF;
    int low16 = raw_key & 0xFFFF;
    char ch = static_cast<char>(std::tolower(low8));

    switch (ch) {
        case 'w': return "Up";
        case 'a': return "Left";
        case 's': return "Down";
        case 'd': return "Right";
        case ' ': return "Control_L";
        case 'e': return "space";
        case 'r': return "Shift_L";
        case 'f': return "Alt_L";
    }

    if (low8 == 10 || low8 == 13) return "Return";
    if (low8 == 9) return "Tab";
    if (low8 == 27) return "Escape";

    switch (raw_key) {
        case 2490368: return "Up";
        case 2621440: return "Down";
        case 2424832: return "Left";
        case 2555904: return "Right";
        default: break;
    }

    switch (low16) {
        case 65362: return "Up";
        case 65364: return "Down";
        case 65361: return "Left";
        case 65363: return "Right";
        default: return nullptr;
    }
}

int main() {
    printf("Starting Linux Pipeline Simulator...\n");

    std::string doom_window_id = find_doom_window_id();
    if (doom_window_id.empty()) {
        printf("Warning: Could not resolve Chocolate Doom window id. Falling back to active-window key send.\n");
    } else {
        printf("Chocolate Doom window id: %s\n", doom_window_id.c_str());
    }

    FILE* pipe = fopen("/tmp/doom_pipe", "rb");
    if (!pipe) {
        printf("Error: Could not open /tmp/doom_pipe\n");
        printf("Run 'mkfifo /tmp/doom_pipe' in the terminal first!\n");
        return -1;
    }

    lcd_init();

    uint16_t frame_buffer[480 * 320];
    size_t required_pixels = 480 * 320;

    while (true) {
        size_t pixels_read = 0;

        while (pixels_read < required_pixels) {
            size_t chunk = fread(frame_buffer + pixels_read, sizeof(uint16_t), required_pixels - pixels_read, pipe);
            if (chunk > 0) {
                pixels_read += chunk;
            } else {
                break;
            }
        }

        if (pixels_read == required_pixels) {
            int i = 0;
            for (int y = 0; y < 320; y++) {
                for (int x = 0; x < 480; x++) {
                    lcd_put_pixel(x, y, frame_buffer[i++]);
                }
            }

            cv::imshow(LCD_NAME, g_canvas);
        } else {
            printf("Pipe closed or stream ended.\n");
            break;
        }

        int key = cv::waitKeyEx(1);
        if (key != -1) {
            int low8 = key & 0xFF;
            if (low8 == 'q' || low8 == 'Q') {
                fclose(pipe);
                return 0;
            }

            const char* doom_key = map_input(key);
            if (doom_key) {
                std::string k_str(doom_key);
                
                if (active_keys.find(k_str) == active_keys.end()) {
                    if (!send_keydown(doom_window_id, doom_key)) {
                        doom_window_id = find_doom_window_id();
                        send_keydown(doom_window_id, doom_key);
                    }
                }
                
                active_keys[k_str] = std::chrono::steady_clock::now();
            }
        }
        
        release_stale_keys();
    }

    fclose(pipe);
    return 0;
}
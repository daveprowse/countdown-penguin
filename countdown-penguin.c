#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <ncurses.h>
#include <signal.h>

// Penguin ASCII art
const char *penguin[] = {
    "   _~_    ",
    "  (o o)   ",
    " /  V  \\  ",
    "/( ___ )\\ ",
    "  ^^ ^^   "
};
const int penguin_height = 5;
const int penguin_width = 10;

// Global variables for cleanup
int running = 1;

// Signal handler for clean exit
void handle_sigint(int sig) {
    running = 0;
}

// Display usage information
void usage(const char *prog_name) {
    printf("Usage: %s <time>\n", prog_name);
    printf("Examples:\n");
    printf("  %s 5m       - 5 minutes\n", prog_name);
    printf("  %s 30s      - 30 seconds\n", prog_name);
    printf("  %s 1h       - 1 hour\n", prog_name);
    printf("  %s 2h30m    - 2 hours 30 minutes\n", prog_name);
    printf("  %s 1h15m30s - 1 hour 15 minutes 30 seconds\n", prog_name);
    exit(1);
}

// Parse time string into seconds
int parse_time(const char *time_str) {
    int total_seconds = 0;
    int num = 0;
    int has_unit = 0;
    
    for (int i = 0; time_str[i] != '\0'; i++) {
        if (time_str[i] >= '0' && time_str[i] <= '9') {
            num = num * 10 + (time_str[i] - '0');
        } else if (time_str[i] == 'h' || time_str[i] == 'H') {
            total_seconds += num * 3600;
            num = 0;
            has_unit = 1;
        } else if (time_str[i] == 'm' || time_str[i] == 'M') {
            total_seconds += num * 60;
            num = 0;
            has_unit = 1;
        } else if (time_str[i] == 's' || time_str[i] == 'S') {
            total_seconds += num;
            num = 0;
            has_unit = 1;
        }
    }
    
    // If no unit specified, assume minutes
    if (!has_unit && num > 0) {
        total_seconds = num * 60;
    } else if (num > 0) {
        // Leftover number without unit, ignore or treat as error
        return 0;
    }
    
    return total_seconds;
}

// Get digit line for large ASCII numbers
const char* get_digit_line(int digit, int line) {
    static const char *digits[10][7] = {
        {"  ###  ", " ## ## ", "##   ##", "##   ##", "##   ##", " ## ## ", "  ###  "},  // 0
        {"   ##  ", "  ###  ", "   ##  ", "   ##  ", "   ##  ", "   ##  ", " ######"},  // 1
        {" ##### ", "##   ##", "     ##", "    ## ", "   ##  ", "  ##   ", "#######"},  // 2
        {" ##### ", "##   ##", "     ##", "  #### ", "     ##", "##   ##", " ##### "},  // 3
        {"    ## ", "   ### ", "  #### ", " ## ## ", "#######", "    ## ", "    ## "},  // 4
        {"#######", "##     ", "###### ", "     ##", "     ##", "##   ##", " ##### "},  // 5
        {"  #### ", " ##    ", "##     ", "###### ", "##   ##", "##   ##", " ##### "},  // 6
        {"#######", "    ## ", "   ##  ", "  ##   ", " ##    ", "##     ", "##     "},  // 7
        {" ##### ", "##   ##", "##   ##", " ##### ", "##   ##", "##   ##", " ##### "},  // 8
        {" ##### ", "##   ##", "##   ##", " ######", "     ##", "    ## ", " ####  "}   // 9
    };
    
    if (digit < 0 || digit > 9 || line < 0 || line >= 7) {
        return "       ";
    }
    return digits[digit][line];
}

// Get colon line
const char* get_colon_line(int line) {
    static const char *colon[7] = {"   ", " ##", " ##", "   ", " ##", " ##", "   "};
    if (line < 0 || line >= 7) return "   ";
    return colon[line];
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Error: No time specified\n");
        usage(argv[0]);
    }
    
    int countdown_seconds = parse_time(argv[1]);
    
    if (countdown_seconds <= 0) {
        fprintf(stderr, "Error: Invalid time format\n");
        usage(argv[0]);
    }
    
    // Parse optional title argument
    char *title = NULL;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-title") == 0 && i + 1 < argc) {
            title = argv[i + 1];
            break;
        }
    }
    
    // Setup signal handler
    signal(SIGINT, handle_sigint);
    
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    
    // Initialize colors
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(1, COLOR_RED, COLOR_BLACK);
        init_pair(2, COLOR_GREEN, COLOR_BLACK);
        init_pair(3, COLOR_YELLOW, COLOR_BLACK);
        init_pair(4, COLOR_BLUE, COLOR_BLACK);
        init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(6, COLOR_CYAN, COLOR_BLACK);
        init_pair(7, COLOR_WHITE, COLOR_BLACK);
        
        // Try to use extended colors for charcoal gray background
        // Color 239 is a dark gray in 256-color terminals
        if (COLORS >= 256) {
            init_pair(9, 10, 239);  // Bright green (10) on dark gray (239)
        } else {
            // Fallback to basic colors
            init_pair(9, COLOR_GREEN, COLOR_BLACK);
        }
    }
    
    // Calculate end time
    time_t end_time = time(NULL) + countdown_seconds;
    
    // Penguin position and movement
    int penguin_x = 0;
    int penguin_y = 3;
    int penguin_direction = 1;
    
    char last_time_str[16] = "";
    
    while (running) {
        int rows, cols;
        getmaxyx(stdscr, rows, cols);
        
        // Calculate remaining time
        time_t current_time = time(NULL);
        int remaining = end_time - current_time;
        
        // Check if countdown finished
        if (remaining <= 0) {
            // Beep sound
            beep();
            
            // Display "TIME IS UP!!" with green text on magenta background
            const char *message = " TIME IS UP!! ";
            int msg_row = rows / 2;
            int msg_col = cols / 2 - 7;
            int msg_len = strlen(message);
            
            clear();
            
            // Draw with proper gray background using chgat
            if (has_colors()) {
                mvprintw(msg_row, msg_col, "%s", message);
                mvchgat(msg_row, msg_col, msg_len, A_BOLD, 9, NULL);
            } else {
                attron(A_REVERSE | A_BOLD);
                mvprintw(msg_row, msg_col, "%s", message);
                attroff(A_REVERSE | A_BOLD);
            }
            
            refresh();
            napms(500);
            
            // Colorful confetti burst animation
            typedef struct {
                int x, y;
                int dx, dy;
                int color;
                int active;
            } Confetti;
            
            int confetti_count = 100;
            Confetti conf[100];
            
            // Initialize confetti from center
            int center_x = cols / 2;
            int center_y = rows / 2;
            
            for (int i = 0; i < confetti_count; i++) {
                conf[i].x = center_x;
                conf[i].y = center_y;
                conf[i].dx = (rand() % 7) - 3;  // Random x velocity
                conf[i].dy = (rand() % 5) - 2;  // Random y velocity
                conf[i].color = (rand() % 6) + 1;  // Random color 1-6
                conf[i].active = 1;
            }
            
            // Animate confetti burst
            for (int frame = 0; frame < 30; frame++) {
                clear();
                
                // Draw message with green text on gray background
                if (has_colors()) {
                    mvprintw(msg_row, msg_col, "%s", message);
                    mvchgat(msg_row, msg_col, msg_len, A_BOLD, 9, NULL);
                } else {
                    attron(A_REVERSE | A_BOLD);
                    mvprintw(msg_row, msg_col, "%s", message);
                    attroff(A_REVERSE | A_BOLD);
                }
                
                // Update and draw confetti
                for (int i = 0; i < confetti_count; i++) {
                    if (conf[i].active) {
                        conf[i].x += conf[i].dx;
                        conf[i].y += conf[i].dy;
                        
                        // Apply gravity
                        conf[i].dy++;
                        
                        // Check bounds
                        if (conf[i].x < 0 || conf[i].x >= cols || 
                            conf[i].y < 0 || conf[i].y >= rows) {
                            conf[i].active = 0;
                        }
                        
                        // Draw confetti square
                        if (conf[i].active && has_colors()) {
                            attron(COLOR_PAIR(conf[i].color));
                            mvaddch(conf[i].y, conf[i].x, '#');
                            attroff(COLOR_PAIR(conf[i].color));
                        } else if (conf[i].active) {
                            mvaddch(conf[i].y, conf[i].x, '#');
                        }
                    }
                }
                
                refresh();
                napms(80);
            }
            
            // Keep message on screen until user presses a key
            // Disable nodelay so program waits for input
            nodelay(stdscr, FALSE);
            
            while (1) {
                clear();
                
                // Draw the final message with gray background and green text
                if (has_colors()) {
                    mvprintw(msg_row, msg_col, "%s", message);
                    mvchgat(msg_row, msg_col, msg_len, A_BOLD, 9, NULL);
                } else {
                    attron(A_REVERSE | A_BOLD);
                    mvprintw(msg_row, msg_col, "%s", message);
                    attroff(A_REVERSE | A_BOLD);
                }
                
                mvprintw(rows - 2, cols / 2 - 20, "Press any key to exit...");
                refresh();
                
                // Wait for any keypress
                int ch = getch();
                if (ch != ERR) {
                    break;
                }
            }
            
            break;
        }
        
        // Convert to minutes and seconds
        int minutes = remaining / 60;
        int seconds = remaining % 60;
        char time_str[16];
        snprintf(time_str, sizeof(time_str), "%02d:%02d", minutes, seconds);
        
        // Only redraw countdown if time changed
        if (strcmp(time_str, last_time_str) != 0) {
            clear();
            
            // Draw large countdown numbers
            int center_row = rows / 2 - 3;
            int center_col = cols / 2;
            
            if (center_row > 0 && center_col > 0) {
                int min_tens = minutes / 10;
                int min_ones = minutes % 10;
                int sec_tens = seconds / 10;
                int sec_ones = seconds % 10;
                
                for (int i = 0; i < 7; i++) {
                    mvprintw(center_row + i, center_col - 20, "%s  %s  %s  %s  %s",
                             get_digit_line(min_tens, i),
                             get_digit_line(min_ones, i),
                             get_colon_line(i),
                             get_digit_line(sec_tens, i),
                             get_digit_line(sec_ones, i));
                }
                
                // Draw title below the countdown if provided
                if (title != NULL) {
                    int title_row = center_row + 10;
                    int title_col = center_col - (strlen(title) / 2);
                    if (title_row < rows && title_col > 0) {
                        mvprintw(title_row, title_col, "%s", title);
                        mvchgat(title_row, title_col, strlen(title), A_BOLD, 9, NULL);
                    }
                }
            }
            
            strcpy(last_time_str, time_str);
        }
        
        // Draw penguin
        for (int i = 0; i < penguin_height; i++) {
            if (penguin_y + i < rows && penguin_x >= 0 && penguin_x < cols) {
                mvprintw(penguin_y + i, penguin_x, "%s", penguin[i]);
            }
        }
        
        refresh();
        
        // Update penguin position
        penguin_x += penguin_direction;
        
        // Reverse direction at edges
        if (penguin_x >= cols - penguin_width) {
            penguin_direction = -1;
        } else if (penguin_x <= 0) {
            penguin_direction = 1;
        }
        
        // Slowly move penguin up and down
        if (current_time % 3 == 0) {
            if (penguin_y <= 2) {
                penguin_y++;
            } else if (penguin_y >= rows / 3) {
                penguin_y--;
            } else {
                penguin_y += (rand() % 3) - 1;
            }
        }
        
        // Sleep for animation
        napms(100);
        
        // Check for user input (q to quit)
        int ch = getch();
        if (ch == 'q' || ch == 'Q') {
            break;
        }
    }
    
    // Cleanup
    endwin();
    
    return 0;
}
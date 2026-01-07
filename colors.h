#ifndef COLORS_H
#define COLORS_H

//Reset all text attributes(color,bold)
#define RESET    "\033[0m"  
//Bold text
#define BOLD     "\033[1m"  
//Standard colors
#define GREEN    "\033[1;32m"
#define BLUE     "\033[1;34m"
#define CYAN     "\033[1;36m"
#define YELLOW   "\033[1;33m"
#define RED      "\033[1;31m"
//Extended colors(using 256-color mode)
#define VIOLET  "\033[38;5;129m"
#define ORANGE  "\033[38;5;208m" 
#define PINK    "\033[38;5;198m"
#define INDIGO  "\033[1;38;5;54m"

#endif
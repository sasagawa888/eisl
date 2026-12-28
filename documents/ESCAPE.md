# Escape sequence
ansi escape sequence library.

A library for cursor control in the terminal. I made it to make a CUI editor. Since it uses a C wrapper, please compile it. Cursor index (1,1) means at the top left of the screen. 

# usage

(import "escape")

# functions

|name                     | explanation               |
|-------------------------|---------------------------|
|(esc-move-home)          | move to row=1 col=1       |
|(esc-move-top)           | move to row=2 col=1       |
|(esc-clear-screen-after) | clear screen after cursor |
|(esc-clear-screen-before)| clear screen before cursor|
|(esc-clear-screen)       | clear screen all          |
|(esc-clear-line-after)   | clear line after cursor   |
|(esc-clear-line-before)  | clear line before cursor  |
|(esc-clear-line)         | clear line all            |
|(esc-move-left-margin x) | move cursor to column x   |
|(esc-move-right)         | move cursor right         |
|(esc-move-left)          | move cursor left          |
|(esc-move-up)            | move cursor up            |
|(esc-move-down)          | move cursor down          |
|(esc-scroll)             | scroll screen             |
|(esc-move-left-n x)      | move cursor left x        |
|(esc-move x y)           | move cursor to row x, column y |
|(esc-fore-black)         | set fore color black      |
|(esc-fore-red)           | set fore color red        |
|(esc-fore-green)         | set fore color green      |
|(esc-fore-yellow)        | set fore color yellow     |
|(esc-fore-blue)          | set fore color blue       |
|(esc-fore-magenta)       | set fore color magenta    |
|(esc-fore-cyan)          | set fore color cyan       |
|(esc-fore-white)         | set fore color white      |
|(esc-fore-origin)        | set fore color origin     |
|(esc-back-cyan)          | set back color cyan       |
|(esc-back-origin)        | set back color origin     |
|(esc-reverse)            | set reverse mode          |
|(esc-reset)              | reset all character attributes (including reverse video, bold, and colors) |
|(esc-bold)               | set bold style            |




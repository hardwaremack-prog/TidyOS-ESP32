# About TidyOS

*This is the About screen built into TidyOS: click the **TidyOS** logo at the bottom left of the taskbar. On the board it ends with live facts about that board (chip, memory, uptime, Wi-Fi).*

## A real computer on a $5 chip

TidyOS turns one ESP32 board - smaller than a stick of gum - into a full desktop computer: windows, a mouse, a word processor, a spreadsheet, bills, a to-do list, pictures, music, a web browser, a password safe, messages, games and more. Any phone, tablet or PC on the Wi-Fi becomes its screen, keyboard and mouse.

## Real multitasking

This is not one program pretending. TidyOS runs on FreeRTOS, a real-time operating system with preemptive multitasking: the scheduler switches tasks a thousand times a second across BOTH processor cores. Music plays, the screen streams to your browser, Wi-Fi keeps working, the little OLED updates and your apps all run at once, and no app can hog the machine. The CPU graph by the clock shows the two cores at work.

## Half a megabyte

The whole system lives in about 520 KB of memory - half a megabyte, the same as a 1984 Macintosh 512K. Of that, only about 245 KB is left for the system and every open app together, after Wi-Fi and the screen take their share. Every buffer, picture and window is squeezed to fit: pictures are cached 4 bits a pixel, documents stream from storage instead of sitting in memory, and the Optimize button hands memory back the moment it's not needed.

## Two ways to see it: VGA and HTML5

VGA edition: the ESP32 makes a real 640 x 480 VGA monitor signal by itself. A handful of resistors on its pins form a tiny digital-to-analogue converter, and the chip's I2S hardware pours pixels out with DMA at 25 million a second, with exact sync pulses, while the processors keep running your apps. A Bluetooth keyboard and mouse connect to it wirelessly. No graphics card, no video chip - just timing done right.

HTML5 edition: no monitor at all. The board keeps its screen in memory and streams it over Wi-Fi to a web page in any browser - phone, tablet or PC. It works out which small pieces of the screen changed (by fingerprinting every row in pieces) and sends only those, compressed, many times a second, so it stays smooth on a little chip. Your keyboard and mouse travel back the other way, key by key and click by click, as if they were plugged in.

Sound goes too: songs stream from the board's own little web server and play in the browser, MIDI music is read on the board and played by a synthesizer written into the page, and the clock's alarm beeps through your speakers. Files drag and drop from your computer onto the desktop, pictures can open in full colour, and the page even fetches weather, headlines and stock prices for the board. A $5 chip with no screen, no speaker and no keyboard ends up with all three, on any device you already own.

## Smaller and smarter, not bigger

When space is tight, the answer is better squeezing, not more hardware. Screenshots and pictures save as PNG through TidyOS's own compressor: a whole screen in about 15 KB instead of 900 KB as a BMP, every pixel exact - and the BMP to PNG button shrinks old pictures the same way. Music can be Opus, the modern codec that sounds like an MP3 at about a third of the size: the flasher page turns MP3, WAV and FLAC into Opus right in your browser, keeping the title, artist and cover, so a 3.8 MB song becomes about 1.4 MB and photos shrink from megabytes to a couple of hundred KB. MIDI songs are only a few KB each and still fill the room with music. The spelling dictionary, the world map and the field guides are packed to a fraction of their size, and documents load a piece at a time. That is how a computer with half a megabyte of memory and a few megabytes of storage holds a whole office, a jukebox and a game shelf.

## About 23,000 lines of code

Around 23,000 lines of C++ make up the system and its apps, plus about 3,000 more of built-in data (a spelling dictionary, a world map, field guides). Its own PNG picture compressor and reader, MIDI player, spreadsheet engine, Excel and Word readers, encryption (AES-256 and PBKDF2 in Latch), a web server, a screen streamer and a sunlit-earth map are all written to run in a few kilobytes each.

## Made possible by 2026 tech

Modern hardware does the heavy lifting: a dual-core 240 MHz chip with Wi-Fi and Bluetooth built in, costing less than a sandwich. Modern software does the rest: the web browser is the display, so no screen or keyboard has to be wired up. And it was built with AI - Claude helped write, test and tune the code piece by piece, hunting down crashes, memory leaks and wasted bytes, to make a stable machine out of very little. This is experimental code, pushed hard.

## Compared with a 1984 Macintosh 512K

Macintosh 512K: Motorola 68000 at 7.8 MHz, one task at a time, 512 KB of memory, 400 KB floppy disk, 512 x 342 black-and-white screen, no networking built in, a 60 watt power supply, 16.5 lb (7.5 kg), and $3,195 (about $9,800 today).

ESP32 running TidyOS: two cores at 240 MHz - very roughly 500 times the processing power - preemptive multitasking, 520 KB of memory, 4 MB of flash plus an SD card of many gigabytes, a 640 x 480 colour desktop, Wi-Fi and Bluetooth, about half a watt, a few grams, and about $5.

Around a hundred times less power than the Mac, for far more computer.

## A mesh radio network with no towers

Switch on the Coms mesh and TidyOS boards talk straight to each other over 2.4 GHz using ESP-NOW, with no router, no internet and no phone network. Every board that hears a message passes it on, so a message hops from board to board - up to 255 hops - and a delivery receipt comes back the same way. One board reaches a few hundred feet through a house, much further in the open; put one up high - an attic, a tower, a hilltop - with a clear line of sight and it can link whole neighbourhoods. With enough boards spread out, a message can cross a town or a city, carried by $5 chips running on power banks and sunlight. It speaks the same language as the Shelf boards, so they join the same mesh.

## Built for when the grid goes down

Half a watt means it runs for days on a phone power bank: a common 10,000 mAh bank (about 37 watt-hours) keeps it going roughly three days non-stop. A small 5-10 watt solar panel runs it all day and refills the bank. It needs no internet: it makes its own Wi-Fi hotspot, so any phone or tablet nearby becomes its screen. Write and print documents, keep lists, bills and passwords, read field guides, check the time around the world, play music and games, and pass messages over the mesh - on less power than a night light.

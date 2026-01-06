Arduino Simon Memory Game

A “Simon”-style memory game built using the Arduino Uno, where players must repeat an increasingly complex sequence of lights and sounds. The game combines visual and audio feedback with user input to create an interactive embedded system.

Overview

Four LEDs display a randomly generated color sequence, each paired with a unique sound produced by a buzzer. The player repeats the sequence using corresponding pushbuttons. With each successful round, an additional LED is added to the sequence, increasing the difficulty.

Features

Randomly generated LED and sound sequences

Increasing difficulty with each round

Four pushbuttons mapped to LEDs and tones

Audio feedback using a buzzer

Serial communication for input logging and debugging

Hardware Used

Arduino Uno

4 LEDs

4 pushbuttons

Buzzer

Resistors

Breadboard and jumper wires

Software

Arduino IDE

C/C++ (Arduino framework)

How It Works

Arduino generates a random LED/sound sequence

LEDs and buzzer play the sequence to the user

User repeats the sequence using pushbuttons

Correct input advances the game; incorrect input resets it

Applications

Embedded systems learning

Human–machine interaction

Game logic implementation on microcontrollers

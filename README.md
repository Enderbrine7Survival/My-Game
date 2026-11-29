# My-Game
Hello, I am learning C++. This is the sample game I am working on.
Currently features a simple gear system. Offensive gear is stored in offensiveGear vector, it's counterpart in deffensiveGear vector.
Class Enemy and Player hold information on entities in the game. (work in progress).
`gearList()` function writes out all available equipment.
`eqSearch()` function searches through received gear vector, returns a pair containing found item's id and true/false whether it's found.
`searchCondition()` function is used for checking conditions (if selected gear matches the gear slot and if player has enough points).
`gearSelection()` combines 3 functions above into 1. (i is an index passed to the functions from this one used for gear indexing).

Compiled using -std=c++11 -Wall -Wextra

CURRENT STATUS :
IN PROGRESS

CURRENTLY WORKING ON : Equipment System

PLANNED : Combat system, Simple animations in cmd, Combat bot, Skill system, Abilities

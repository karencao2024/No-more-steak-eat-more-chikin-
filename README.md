# Game Design Document

## Section 0: Summary
### Title: 
No More Steak, Eat More Chicken
### Team members: 
Aruesha Srivastava, Grace To, Karen Cao 
### Concept statement: 
“No More Steak, Eat More Chicken” is a platformer game where you play as a rebellious cow escaping your deadly fate on the farm. Dodge bullets, jump over spikes, and avoid angry farmers as you make your escape towards the safety of your house on the other side of the map.

## Section 1: Gameplay
Our game “No More Steak, Eat More Chicken” utilizes the player, a cow, which starts at the bottom left corner of the screen and has to go through various obstacles to reach the end, its wife – a pink cow, and win the game. The concept is based on a cow escaping a farm, with opponent farmers integrated throughout the game as shooters and stationary obstacles. The game progresses with the player needing to reach the end of the game by passing through and avoiding obstacles (bullets, stakes, stikes, farmers – which can be killed by jumping on their head). The player wins if they reach the end of the game (the wife), and loses if they use up all their hearts in a health bar. The player starts with 3 hearts, and they progressively lose hearts as they collide with obstacles or get shot (-1 heart lost, respectively). Whenever a cow loses a heart, it will be get red. The cow also has chances to gain a heart by eating health grass which will allow it to last longer in the game (with a max of 3 hearts at any point in the game). The goal of the game is for the cow to reach its wife in a minimal amount of time, with the player able to see their time score on the side. To aid the player, the game also has a dash point feature (used by pressing the 'd' key) with the player having a maximum of 3 dash points, which get accumulated as they slide through mud (+1 dash point per mud slide), with the mud placed in different locations on platforms across the game’s course. The player is free to use the dash point to speed up for a 1-second interval at any point of the game. The game can last for a maximum of 5 stages (each with a randomized obstacle course the cow must pass) after which the player will reach the end of the game. Each stage lasts from the left end to the right end of the screen, after which the screen switches to the next stage and the cow starts back at the left side of the screen.

The keyboard will be the controller and main outlet for the user to interact with the game. The arrow keys will move the cow left and right, and the space bar will allow the cow to jump. The down key can be used to duck bullets, and the 'd' key can be used to use dash points. We will be using our sprites for all of the graphics and backgrounds. Our game will incorporate the physics engine by emulating realistic jumps with the gravity force and landing on platforms and acceleration due to mud. We will also incorporate collision detection between the cow and its enemy, enemy bullets, stakes, and spikes. 



## Section 2: Feature Set
### Priority 1:
- Aruesha: Implement cow movement with constant velocity (key handling with left and right arrow keys and ducking feature) 
- Aruesha: Implement scene switches between stages for a maximum of 5 randomized scenes. 
- Karen: Create a function for collision detection between the cow and obstacles 
- Grace: Implement background physics (Spikes, Platforms, Mud) 


### Priority 2:
- Karen: Implement two types of farmers - one type of farmer that shoots bullets when the cow comes near and one type of farmer that is stationary and holds a fork (instantly kills the cow when they collide)
- Grace: Implement cow arrow key movement (jumps with gravity force including double jumps, key handling with space bar, ducking/sliding) 
- Aruesha: Draw graphics/sprites for the player (cow, ducking cow), background/setting (platforms, scenes), and obstacles (bullets, stakes, farmers)
 

### Priority 3:
- Karen: “Grass” food level-ups, which increase the health bar by adding a heart, render a clock on the screen under the health bar to keep track of time elapsed in the game
- Aruesha: Implement a dynamically updating health bar with three hearts. Every time the player touches an obstacle, the number of hearts decreases by 1. Every time the player touches a health grass, the number of hearts increases by 1. When the player loses all their hearts, the game ends.
- Grace: When you lose a heart, implement a red “freezing” graphic that momentarily stops the player. 

### Priority 4:
- Aruesha: Implement end screen changes, with graphics
- Karen: Implement “MOOve outta my way” or just “MOO” sound effects, draw the end scene (cows kissing and with their calf living happily forever after, yipee!), show the max score leaderboard (minimum time taken to beat the level) on the end screen
- Grace: implement dash points gained through sliding in mud graphics (can be used to increase the player’s velocity, which will help with completing the game in less time)

## Section 3: Timeline
Our timeline includes checkpoints where the team will ensure priorities are finished, with the final checkpoint required to have a functioning game:

[May 17th – May 25th, 2025]: Priority 1 features work period
- Priority 1 Checkpoint [May 25th, 2025]: Features designated as priority 1 must be completed by each team member

[May 25th – June 1st, 2025]: Priority 2 features work period
- Priority 2 Checkpoint [June 1st, 2025]: Features designated as priority 2 must be completed by each team member

[June 1st – June 5th, 2025]: Priority 3 & 4 features work period
- Priorities 3 & 4 Checkpoint [June 5th, 2025]: Features designated as priority 3 & 4 must be completed by each team member

[June 5th – June 8th, 2025]: Game finalization work period

[June 8th, 2025]: Full game finished.


## Section 4: Disaster Recovery
### Grace:
Grace:
If I am not able to finish my priority 1 features in time, I would not implement the dash points feature because it’s not as essential to the game, and instead focus on adding more background features that are easier to implement like tubes, trampolines, and other boosts/obstacles. I would also simplify all the graphics, like player movement and the freezing graphics when the player loses a heart, so that I can have time to finish the more important features. 


### Karen:
To recover from falling behind, I could reduce the complexity of some of my assigned features. For example, if I can’t get the farmers to shoot bullets when the cow is near, I can just periodically have the farmers shoot bullets regardless of where the cow is. Additionally, I will prioritize keeping track of the total time of game play and if I don’t have enough time, I may not display the leaderboard or keep track of the best time. 

### Aruesha:
My method for disaster recovery in case I fall behind is that for the graphics, I could reduce the complexity into simple polygon structures with limited detail. For the health bar, instead of incorporating a complex hearts format, I would simplify it into a points system (for example, the cow starts with 3 points), and the number would be listed on the side and count down as the cow gets shot, runs into a farmer, etc. For the win/lose screens, instead of creating a separate screen, I could just ensure that once the game ends, it outputs a text with “You Won!” or “You lost!”. If I get stuck, I will make sure to attend office hours and consult TAs and other staff about how to best implement features.

Overall, as a group, for disaster recovery, we are dedicated to setting up times to meet frequently as needed to ensure every member of the group is on track and able to pace themselves reasonably according to the timeline for the game project.


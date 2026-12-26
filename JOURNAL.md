---
title: "dog driver"
description: "a robot dog that walks on 4 feet then folds its legs one at a time and drives on 4 wheels"
created_at: "2026-12-25"
---

## December 25, 2026: the idea

saw a video of a quad robot that walks and then folds its legs and drives on wheels and wanted to make one like that legs can go over things but they are slow and wheels are fast but only on a flat floor so i want both the foot and the wheel are both on the last part of the leg just at diffrent angles so when the knee turns one goes up and the other one touches the floor no extra motor for changing the mode the same 3 servos that walk also do the change

not making the full robot first bcz any mistake in the leg would come 4 times so its just one leg for now and it has to lift 1 kg if one leg cant do it there is no point making 4

![not my robot this is the video i am following walking on the left and driving on the right](docs/journal/idea_walk_and_drive.png)

**Total time spent: 1.5hr**

## December 25, 2026: choosing the servos and finding the parts

each leg has 3 servos so thats 12 in total i had a lot of mg996r but they are broken so 8 new ones are in the bom didnt want them everywhere also bcz they are too bulky and heavy so only lift and knee get the mg996r those two hold the weight of the robot swing just moves the leg front and back so a small mg90s is there the wheels get the normal yellow gear motors and one esp32 runs everything but the esp32 cant easily run 12 servos by itself so a pca9685 board makes the signal for all of them and it needs only 2 wires from the esp32

| part | how many | job |
|---|---|---|
| mg996r servo | 8 | lift and knee |
| mg90s servo | 4 | swing the leg front and back |
| yellow gear motor and wheel | 4 | driving |
| esp32 | 1 | runs the code |
| pca9685 board | 1 | sends the signal to all 12 servos |
| tb6612fng | 1 | runs the wheel motors |
| 3s lipo 105 x 34 x 21 mm | 1 | power |

then went looking for 3d models of every part bcz the printed pieces have to fit around them got step files for both servos and the motor and wheel and the esp32 and servo board but the lipo and power switch and regulator and motor driver had no file so for now they are just plain blocks with a size and even the step files can be a little wrong so everything gets measured again before printing i wanted the robot to be 1.5 kg but when i added up the parts it came to around 1.8 to 1.9 kg so the servos have more to carry than i planned

![where the servos sit the small one on top is swing and the 2 big ones are lift and knee](docs/journal/leg_v2_from_side.png)

**Total time spent: 2hours**

## December 25, 2026: making the test leg in cad

made one full leg in fusion around the models of the servos and motor and wheel and took every size from them the mg90s stands up at the hip and turns the whole leg front and back after it comes the first mg996r that lifts the leg then the thigh and at the other end of the thigh is the second mg996r which is the knee and under the knee is the last part with the foot on one side and the motor and wheel on the other

| what | size |
|---|---|
| mg996r body | 40.8 x 20.5 mm |
| mg90s body | 22.8 x 12.2 mm |
| wheel | 69 mm |
| swing joint to lift joint | 30 mm |
| lift joint to knee | 70 mm |
| gap left around the servos | 0.3 mm |

the 0.3 mm gap is bcz printed holes come out a little smaller than the cad and then the servo dosent go in i had also guessed the length of the mg90s shaft and when i measured it on the model it was 2.5 mm shorter so my first hip bracket would not have fit at all changed the bracket 2.5 mm looks like nothing on the screen but that print would have gone straight in the bin

![the leg from 4 sides](docs/journal/leg_v2_real_models.png)

**Total time spent: 2hours**

## December 25, 2026: finding how much the knee has to turn

the knee is what changes it from feet to wheels so had to find how much it should turn when the knee is at 0 the wheel is down and at 62 degrees the foot points down and it is as low as the wheel was so the hip stays around 97 mm high in both modes and the robot dosent jump up or drop when it changes the code also uses this same angle all the sizes are parameters so if i want a longer thigh i change one number and the whole leg changes with it no drawing again then moved all 3 joints to 36 diffrent positions in the cad to see if something hits and nothing does

![the real servo and motor and wheel models on the leg](docs/journal/parts_on_leg.png)

**Total time spent: 1hour**

## December 25, 2026: making the servo shaft hold the leg

the leg moved fine in cad but cad dosent care about gravity or screws and when i went through it again nothing was really holding the servo shaft without something there the shaft would just spin inside the plastic and the leg would fall normally a plastic arm called a horn goes between the servo and the part but here i wanted the printed part to go straight on the servo so it now has a socket with teeth on the inside that match the teeth of the shaft and a screw goes in the middle hole the teeth stop it from slipping when the leg pushes and the screw stops it from coming off

![the teeth inside the socket sit on the servo shaft](docs/journal/leg_v3_socket_close.png)

it is 25 teeth for the mg996r and 21 for the mg90s but the 21 is from other people measuring it so it needs a small test print before making the full part if it is loose or too tight only one number called spline_fit has to change in the cad and the socket comes again with the new size

**Total time spent: 3hours**

## December 25, 2026: making the holes flat and checking the leg again

was looking at the sockets close up and saw that all the holes had cone shaped bottoms like a drill tip a bearing or a screw head cant sit flat on that and a crooked bearing makes the joint tight and wears out fast from outside the holes looked fine so i had not seen it till now made 29 holes flat

![the hole for the bearing is flat now](docs/journal/leg_v3_flat_holes.png)

| problem | what would happen | fix |
|---|---|---|
| nothing holding the servo shaft | the joint slips and the leg falls | a socket with teeth and a screw in the middle |
| holes had cone shaped bottoms | bearings and screw heads dont sit flat | made 29 holes flat |

the other side of the lift and knee joints sits on a small bearing so the servo shaft is not holding all the weight from one side checked all 36 positions again after the changes and still nothing hits so i am calling this prototype 1 its only cad for now and the 1 kg test is not done what i am not sure about is the mg90s when the robot turns on the spot with its wheels they drag sideways and push on the swing joint and that small servo could be too weak for it

![prototype 1 with the socket at bottom left and the mg90s cap at bottom right](docs/journal/leg_v3_sockets.png)

**Total time spent: 2.5hours**

## December 25, 2026: making the body

the body is a box of 169 x 71 x 70 mm with a tray inside and a lid with vents for the heat the lipo is one of the heaviest things in it so it sits right on the floor of the box with the motor driver low weight makes the robot harder to tip the regulator and servo board and esp32 go on the tray above so if something is wrong with a board you just open the lid

![inside the body with the lid off](docs/journal/body_inside.png)

placed the boards and ran a check for parts that are inside other parts and one row of the esp32 pins was going into the battery a pin poking a lipo can short it and thats how they catch fire the step file of the esp32 had that row of pins as a loose part so it was sitting in the wrong place fixed that and also cut 2 small notches in the tray where the solder under the boards was touching just by looking at the model i would not have found any of this

![servo board and esp32 on the tray](docs/journal/body_boards_close.png)

**Total time spent: 3.5hours**

## December 25, 2026: putting 4 legs on the body

put 4 legs on the body all 4 are the same just turned around so there is only one kind of leg to print and a spare one fits anywhere the hips of the front and back leg are 124 mm apart moved them in 35 positions and no leg hits the body but the front and back leg on the same side hit each other if both swing 10 degrees towards each other 5 degrees is ok if that happens on the robot 2 servos push against each other and get hot and burn i could make the body longer or just keep the legs away from each other and went with the second one so the body stays the same size when walking the front legs stay more to the front and the back legs more to the back and the walking code puts the feet 25 mm further out for this

![driving on the left and walking on the right](docs/journal/body_drive_walk.png)

the lipo and switch and regulator and motor driver are still plain blocks so the real ones have to be measured before printing the body or the holes for them can come in the wrong place

**Total time spent: 1.5hours**

## December 25, 2026: wiring the whole robot

made the wiring in cirkit designer the robot runs on a 3s lipo that is around 11.1 v and goes up to 12.6 v when full servos cant take that so a regulator brings it down to 6 v and that goes to the 12 servos and the esp32 and the motor driver the plus wire goes from the lipo to the switch first and then to the regulator so the switch cuts everything my first diagram had 30 parts and 84 wires with 2 motor drivers and a fuse and extra boards only for joining 6 v and ground that is a lot of soldering and a lot of places where a wire can come loose

![first wiring](docs/journal/wiring_v1_bus_boards.png)

so went through it part by part to see what can go the boards for 6 v and ground were only joining wires so took them out now each leg gets its own 6 v wire and ground wire from the regulator and it goes from swing to lift to knee the second motor driver was also not needed bcz one tb6612fng has 2 channels so the left side wheels are on one and the right side wheels are on the other when one side goes forward and the other goes back the robot turns on the spot like a tank

| | first | final |
|---|---|---|
| parts | 30 | 23 |
| wires | 84 | 63 |
| boards only for joining 6 v and ground | yes | no |
| motor drivers | 2 | 1 |
| fuse | yes | no |

![final wiring](docs/journal/wiring_v3_one_driver.png)

**Total time spent: 2.5hours**

## December 25, 2026: checking the wiring for real life and choosing the pins

some things in the diagram look strange if you dont know why they are there the servo power dosent go through the servo board bcz 12 servos can pull more than its thin tracks can take so the board only sends the signal all the grounds are joined together bcz if they are not the signal has nothing to compare with and the servos shake or dont move the 2 motors on one side share one channel and it is rated for around 1.2 a so if the wheels get stuck the driver can get hot and the fuse is not in the drawing to keep it simple but **if you build this put a fuse on the battery plus wire bcz if a wire shorts nothing else stops the current and a lipo can catch fire**

![lipo on the right then the switch then the regulator](docs/journal/wiring_power_close.png)

wrote all the pins in a table too bcz the code has to use the same ones if even one is diffrent the wrong thing moves and good luck finding why on the servo board every leg takes 3 channels in a row and it always goes swing then lift then knee so the code can find any servo just by counting

| from the esp32 | pin | goes to |
|---|---|---|
| sda and scl | 21 and 22 | servo board |
| left wheels speed | 25 | tb6612fng |
| left wheels direction | 26 and 27 | tb6612fng |
| right wheels speed | 32 | tb6612fng |
| right wheels direction | 33 and 14 | tb6612fng |
| standby | 13 | tb6612fng |

| servo board channels | leg |
|---|---|
| 0 1 2 | front left |
| 3 4 5 | rear left |
| 6 7 8 | front right |
| 9 10 11 | rear right |

**Total time spent: 2.5hours**

## December 26, 2026: making the remote

first i was going to control it from the phone but with real sticks you can steer without looking at a screen so made a remote it has 2 ky-023 joysticks and a power switch and one esp32 and a 3s battery holder and a small regulator called lm2596 that makes 5 v it is in its own cad file so the dog file stays clean the box is 165 x 103 x 31 mm and prints in 2 parts with 4 screws for the lid

![the remote from outside](docs/journal/remote_outside.png)

the battery holder is the biggest part so it goes in the middle and the sticks go on both sides of it where the thumbs are checked it for clashes the same way as the body and found that 2 of the posts under the esp32 were touching its EN and BOOT buttons EN is the reset button so the esp32 could stay in reset all the time and look like a dead board and who would think its the plastic under it cut the posts so the buttons are free and tilted both sticks 30 degrees in the cad to be sure they dont touch the lid

![inside battery in the middle and esp32 on the top left](docs/journal/remote_inside.png)

**Total time spent: 2hours**

## December 26, 2026: power and pins of the remote

inside the remote the battery goes to the switch and then to the lm2596 that gives 5 v to the esp32 and the esp32 gives 3.3 v to the joysticks the sticks are only on pins 32 to 35 bcz some of the other analog pins stop working when the radio is on

| remote part | esp32 pin |
|---|---|
| left stick x and y | 34 and 35 |
| left stick button | 25 |
| right stick x and y | 32 and 33 |
| joystick + | 3.3v |

![open remote with the esp32 at the back left and the lm2596 at the back right](docs/journal/remote_open.png)

two things here can kill the esp32 so be careful with them **the joystick says +5v on it but connect it to 3.3v bcz the esp32 pins cant take 5 v** and **set the lm2596 to 5.0 v with a multimeter before connecting the esp32** bcz it has a small screw that sets the voltage and you dont know where it is set when it is new and the battery side is 11 v

**Total time spent: 1.5hours**

## December 26, 2026: coding 1 the 3 codes and the address

started with the radio bcz without it i cant control anything made 3 small codes and not one big one so i can upload and check each of them alone no extra library is needed only what comes with the esp32

| folder | what it does |
|---|---|
| [mac_checker](code/mac_checker/) | shows the address of the robot esp32 |
| [remote](code/remote/) | reads the sticks and sends them |
| [robot](code/robot/) | gets the message and moves the legs and wheels |

they talk with esp now that is a way for 2 esp32 boards to send small messages straight to each other so no router or phone is needed and it works outside also every esp32 has its own address called a mac address and the remote needs the one of the robot to know who to talk to so first upload mac_checker to the robot esp32 and it prints the address again and again on the serial monitor in the same form the code needs so you just copy it to the top of remote.ino

![the robot address and the pins of the remote](docs/journal/code_remote_top.png)

**Total time spent: 3hours**

## December 26, 2026: coding 2 sending the sticks to the robot

a cheap joystick dosent rest exactly in the middle so when the remote turns on it reads each stick 64 times and takes the average as the middle so dont touch the sticks while turning it on the first 8 percent of movement is also ignored bcz the reading always shakes a little and without that the robot would slowly creep by itself then it turns every stick into a number from -100 to 100 and sends all of them with the button 50 times in one second the small light on the esp32 is on when the robot really got the message so you can see if they are connected

![the loop of the remote](docs/journal/code_remote_send.png)

on the robot side every message has a key number in it and if the size or the key is wrong it is thrown away so some other esp32 nearby cant move it by mistake the robot also saves the time of the last message and if nothing comes for half a second it acts like the sticks are in the middle so the wheels stop and it dosent run away when the remote goes off or the battery dies

![the robot side of the radio](docs/journal/code_radio.png)

| on the remote | robot |
|---|---|
| hold left stick button | stands up or sits down |
| left stick | forward back and turn |
| right stick sideways | side step only when walking |

the button has to be held for 0.7 seconds bcz it is under the thumb and it is easy to press it while steering and you dont want the robot to sit down in the middle of a walk

**Total time spent: 2.5hours**

## December 26, 2026: coding 3 finding the angles of the leg

writing the angle of 12 servos for every small movement would take forever so i only tell the code where the foot should go and it finds the angles this is called inverse kinematics it sounds hard but its a triangle the lift joint and the knee and the foot are the 3 corners two sides never change the thigh is 70 mm and knee to foot is 96 mm and the third one is how far the foot is from the lift joint and if you know all 3 sides you can find the angles

![the dotted line is the only side that changes](docs/journal/leg_triangle.png)

in the code this is the solve function it does swing first bcz that is only the direction from the hip to the foot when you look from the top then it takes away the 30 mm of the hip and what is left is the flat triangle that gives lift and knee the same function works for the wheel also just with the length to the wheel and not to the foot so there is only one place to fix if something is wrong the left and right legs are mirrored so there is a side number that is 1 or -1 and it flips the swing

![solve gets the foot position and gives back 3 angles](docs/journal/code_leg_math.png)

**Total time spent: 2hours**

## December 26, 2026: coding 4 turning the angles into servo signals

a servo dosent understand angles it wants a pulse but before that the last lines of solve stop every angle at a limit without them one wrong position could push the servo into the printed part and it would keep pushing till it burns then the angle becomes a pulse 1500 microseconds is the middle and every degree adds around 11 and it never goes under 600 or over 2400 the middle is the normal standing position so when fixing the leg on the servo you put the servo in the middle and the leg straight out with the foot down

![angle to pulse and then to the servo board](docs/journal/code_servos.png)

no two servos are exactly the same so every joint has a trim number to fix it by a few degrees when a real leg is on the table and some can also turn the other way so there is a direction setting too all these numbers and the pins and sizes are in one file called config.h so you dont have to search in the code when it stands up the legs turn on 0.2 seconds apart if all 12 servos start at the same time they pull a lot of current and the voltage can drop and restart the esp32

**Total time spent: 2hours**

## December 26, 2026: coding 5 planning the steps

it moves only one leg at a time so 3 feet are always on the floor the 3 feet make a triangle and the weight has to stay inside it or the robot tips over with the body in the middle the weight is right on the edge of that triangle when one leg goes up so the body has to lean first it leans to the front and then the rear left leg steps and then the rear right then it leans to the back and the front left leg steps and then the front right one full round takes 2.4 seconds and every foot goes 25 mm up when it steps the 3 feet on the floor slowly push back at the same time and that is what moves the robot forward

![one leg up and the other 3 hold it](docs/journal/walk_one_leg_up.png)

**Total time spent: 1.5hours**

## December 26, 2026: coding 6 it would have fallen

ran the walking code in a simulation on the mac before putting it on real servos and good that i did bcz it would have fallen when all the sticks are pushed at once the weight goes 12.6 mm outside the feet forward and side and turn were all getting added together so the feet had to go too far tried 36 diffrent settings and in the end changed 3 things all the sticks share one limit now so if you push all of them each one gets less and the body leans more and the speed changes slowly over 2 seconds

| | first | now |
|---|---|---|
| body lean | 25 mm | 30 mm |
| stick speeds | each stick had its own | all share one limit |
| speed change | sudden | slow over 2 seconds |
| weight at the worst time | 12.6 mm outside | atleast 14 mm inside |

![orange is the first try and blue is now](docs/journal/walk_balance.png)

in the code the line with total is the shared limit and the 3 speed lines under it are the slow change when you leave the sticks it dosent stop with a leg in the air it finishes the steps and puts all 4 feet back in their normal place and then stands

![the walking code](docs/journal/code_walk.png)

its very slow only 1.6 cm in one second but it stays up even with random stick moves and anyway the wheels are there for going fast the simulation thinks the weight is exactly in the middle of the body and the real one wont be bcz the lipo is heavy so this has to be checked again on the real robot

**Total time spent: 3hours**

## December 26, 2026: coding 7 planning the fold

this is the part i wanted from the start and also the most risky one bcz for some time the robot stands on feet and wheels together it changes one leg at a time so the other 3 can hold it first the body leans 30 mm away from the leg so there is no weight on it then the leg goes up then the knee turns 62 degrees so the wheel points down and then the leg comes down on the wheel the leg goes up before the knee turns bcz if it turned on the floor the foot would scrape and push the robot over

![standing then leg up then knee turned then all 4 on wheels](docs/journal/fold_one_leg.png)

**Total time spent: 1hour**

## December 26, 2026: coding 8 folding all 4 legs in order

one leg can fold now so same thing for all 4 the order is front left then rear right then front right then rear left so front left and rear right that are opposite corners go first and then the other 2 corners and every step takes around half a second so one leg is about 2 seconds and all 4 take around 9 seconds in the code the 4 steps are called stages and when the last one is done that leg is saved as folded and turn goes to the next leg when all 4 are done the body comes back to the middle going back to feet is the same code just with toWheels false so didnt have to write it two times

![the transform function](docs/journal/code_fold.png)

every movement goes through a function called smooth it starts slow and ends slow bcz a servo that jumps shakes the whole robot when it is on 3 legs the wheels are only allowed to spin after all 4 are down if they spin while it is folding it could pull itself over the wheel power also goes up in small steps and stops at 200 out of 255 so the motors dont jerk to be sure the real shape can do this put 33 walking and folding positions from the code on the cad and nothing new hits

**Total time spent: 2hours**

## December 26, 2026: adding a slide switch for dog or car

till now you had to hold the right stick button to change from feet to wheels and nobody would know that just by looking at the remote so there is a slide switch on the lid now between the sticks left is dog and right is car and both words are pressed into the lid so they cant rub off only the lid had to change for this the body of the remote is the same as before

![the slide switch is between DOG and CAR](docs/journal/remote_slide_switch.png)

the switch needs only 2 wires the middle pin goes to the esp32 and the car side goes to ground when it is on car the pin is joined to ground and when it is on dog nothing is joined and the esp32 holds the pin high by itself so no resistor is needed the full remote is 7 parts and 16 wires

| slide switch pin | goes to |
|---|---|
| middle | esp32 pin 26 |
| car side | gnd |
| dog side | nothing |

![full wiring of the remote](docs/journal/wiring_remote.png)

**Total time spent: 2hours**

## December 26, 2026: coding 9 making the robot follow the switch

the old code was made for a button and a button only says change but a slide switch always shows which mode it should be in so now the remote keeps sending dog or car and the robot folds only if it is in the other one the switch also has to stay in one place for 0.7 seconds before the robot believes it so a small bump dosent start a fold

![ModeSwitch waits till the switch is steady](docs/journal/code_mode_switch.png)

there is also a third mode called noMode for when the signal is lost bcz if no signal meant dog the robot would start folding every time the remote goes off and if it is walking when you move the switch the speed is made 0 first so it finishes its steps and stands and only then it folds

![the main loop of the robot](docs/journal/code_robot_loop.png)

tested it in diffrent ways but only in simulation

| test | what the robot did |
|---|---|
| moved the switch while walking | stopped first and then folded |
| bumped the switch | nothing |
| switched back in the middle of a fold | finished it and then went back |
| signal lost | did not start a fold |
| turned on with the switch on car | stood up and then folded |

all 3 codes compile for the esp32 but nothing has run on real parts yet the message between the 2 esp32 changed so the key number also changed and both have to be uploaded again or they wont listen to each other the slide switch in the cad is a plain block so the real one has to be measured before printing the lid

**Total time spent: 3hours**

## December 26, 2026: putting it all in one repo

my files were all over the place so put everything in one repo now anyone can find the cad and code and wiring without asking me the fusion file is there to change things and the step file opens in any other cad program and the stl files are for printing

| folder | what is in it |
|---|---|
| [cad/dog](cad/dog/) | fusion file and full step file and stl files of the dog |
| [cad/remote](cad/remote/) | same for the remote |
| [code](code/) | the 3 codes |
| [wiring](wiring/) | wiring of the dog and the remote |

the dog is 35 printed pieces the body and tray and lid are one each and each leg has 8 so the files with x4 in the name are printed 4 times opened the exported files again to check them and one leg was bent in a wrong position so made it straight in the exported one and checked that the number of parts and the size were the same after that

![whole dog in cad on its wheels](docs/journal/dog_assembly.png)

**Total time spent: 2hours**

## December 26, 2026: what is not tested and what is next

the design and wiring and code are done but all of it is still on the computer so i cant say it works yet the 21 teeth of the mg90s socket are not tested and i dont know if the mg90s is strong enough to turn the robot the real weight is also only a sum of parts and some servos can turn the wrong way so the first test has to be with the legs off so nothing breaks if one goes the other way

![this is still only cad](docs/journal/body_walking.png)

now i have to measure the real switches and regulator and motor driver and fix the blocks in the cad then print one leg and see if the sockets even fit on the servos and then lift 1 kg with it if it can do that i will make all 4 legs and test them off the floor then let it stand and drive and fold and walking is last bcz thats the hardest one

**Total time spent: 1hour**

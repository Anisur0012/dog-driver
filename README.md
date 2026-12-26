# dog driver

**a robot dog that walks on 4 feet and drives on 4 wheels**  
it walks like a dog then folds its legs one at a time and drives like a car and you control it with a remote right now the cad and wiring and code are done and the walking is tested only in simulation the real robot is not built yet

[journal](JOURNAL.md) · [cad](cad/) · [wiring](#wiring) · [code](code/) · [bom](BOM.csv)

**want to make it** start from [parts](#parts) and go down in the same order [printing](#printing) · [set the power boards](#set-the-power-boards) · [upload the code](#upload-the-code) · [centre the servos](#centre-the-servos) · [make the legs](#make-the-legs) · [make the body](#make-the-body) · [wiring](#wiring) · [make the remote](#make-the-remote) · [first test](#first-test)

![driving on the left and walking on the right](docs/journal/body_drive_walk.png)

## from one leg to the full robot

| one leg | the body | the remote |
|:---:|:---:|:---:|
| ![one leg and its sockets](docs/journal/leg_v3_sockets.png) | ![inside the body](docs/journal/body_inside.png) | ![remote with the dog and car switch](docs/journal/remote_slide_switch.png) |
| [fixing the leg](JOURNAL.md#december-25-2026-fixing-the-leg-so-it-works-when-printed) | [making the body](JOURNAL.md#december-25-2026-making-the-body-and-putting-4-legs-on-it) | [making the remote](JOURNAL.md#december-26-2026-making-the-remote) |

## how it works

the foot and the wheel are both on the last part of the leg but at diffrent angles so turning the knee 62 degrees picks which one touches the floor and no extra motor is needed for changing each leg has 3 servos swing moves the leg front and back and lift moves it up and down and knee bends it

when walking it moves one leg at a time so 3 feet are always on the floor and the body leans first so the weight stays between those 3 feet when you move the switch to car it folds one leg at a time in the same way and the wheels can spin only after all 4 are down

![standing then leg up then knee turned then all 4 on wheels](docs/journal/fold_one_leg.png)

the remote and the robot both have an esp32 and they talk with esp now so no wifi or phone is needed if the signal is lost for half a second the wheels stop

## results till now

all of these are from simulation or cad and not from a real robot

| what | result |
|---|:---:|
| walking speed | 1.6 cm in one second |
| weight inside the feet at the worst time | atleast 14 mm |
| changing from feet to wheels | around 9 seconds |
| all 4 codes compile for the esp32 | yes |
| driving speed | not measured |
| real weight | not measured but the parts add up to 1.8 to 1.9 kg |
| battery time | not measured |

## parts

every part with its price and link is in [BOM.csv](BOM.csv) it comes to 184.01 usd with the filament and tools but without shipping the main ones are

| part | how many | job |
|---|:---:|---|
| mg996r servo 180 degree | 8 | lift and knee |
| mg90s servo 180 degree | 4 | swing |
| yellow gear motor and wheel | 4 | driving |
| esp32 30 pin | 2 | one in the robot and one in the remote |
| pca9685 board | 1 | sends the signal to the 12 servos |
| tb6612fng | 1 | runs the wheel motors |
| 12 a step down converter | 1 | battery to 6 v |
| 3s lipo 105 x 34 x 21 mm | 1 | power of the robot |
| 18650 cell | 3 | power of the remote |

one 1 kg filament roll is enough bcz all the printed parts are 757 cubic cm and that is around 960 g of petg even if printed fully solid if you already have a multimeter or soldering iron or allen keys then you can leave those

use the m3 x 6 screws only for the battery holder of the remote bcz the m3 x 8 is too long there and comes out from the bottom

buy the 180 degree mg996r and not the 360 one bcz the 360 one only keeps spinning and cant hold a leg

## printing

![all the parts of one leg](docs/build/leg_parts.png)

| file | print | goes where |
|---|:---:|---|
| [dog-leg-hip-x4](cad/dog/dog-leg-hip-x4.stl) | 4 | bolts on the body and holds the mg90s |
| [dog-leg-swing-arm-x4](cad/dog/dog-leg-swing-arm-x4.stl) | 4 | turns inside the hip and holds the lift servo |
| [dog-leg-cap-x4](cad/dog/dog-leg-cap-x4.stl) | 4 | joins the mg90s shaft to the swing arm |
| [dog-leg-thigh-x4](cad/dog/dog-leg-thigh-x4.stl) | 4 | holds the knee servo |
| [dog-leg-thigh-plate-x4](cad/dog/dog-leg-thigh-plate-x4.stl) | 4 | joins the lift servo shaft to the thigh |
| [dog-leg-shin-x4](cad/dog/dog-leg-shin-x4.stl) | 4 | holds the foot and the wheel motor |
| [dog-leg-shin-plate-x4](cad/dog/dog-leg-shin-plate-x4.stl) | 4 | joins the knee servo shaft to the shin |
| [dog-leg-foot-x4](cad/dog/dog-leg-foot-x4.stl) | 4 | the foot |
| [dog-body](cad/dog/dog-body.stl) and [dog-tray](cad/dog/dog-tray.stl) and [dog-lid](cad/dog/dog-lid.stl) | 1 each | the body |
| [remote-body](cad/remote/remote-body.stl) and [remote-lid](cad/remote/remote-lid.stl) | 1 each | the remote |

all 4 legs are the same so there is no left or right part the biggest piece is 169 mm long so a 180 mm bed is enough

nothing is printed yet so these settings are only where i will start from petg or pla+ with 0.2 mm layers and 4 walls and 40% infill for the leg parts and 20% for the body and remote keep the caps and thigh plates and shin plates flat with the toothed hole facing up so the teeth come clean and put both lids with the outer side on the bed turn on supports for the hip and swing arm and thigh and shin and foot

**measure your real parts before printing** the switches and the step down converter and the motor driver and the lipo are plain blocks in the cad so their holes can come a little wrong the bom wheel is 65 mm and the one in the cad is 69 mm so check that also all the sizes are parameters in the fusion file so changing a number changes the part

print one cap and one thigh plate and one shin plate first and push them on the servo shafts they should go on tight by hand if they are loose or dont go in change `spline_fit` in the fusion file then print one full leg and try to lift 1 kg with it before printing the other 3

## set the power boards

do this before anything else is connected bcz they can come set to any voltage and the battery is 11 v or more so it can burn the esp32

1. connect only the battery to the IN side of the board and check plus and minus twice use the fuse on the plus wire from this step only
2. put the multimeter on the OUT side
3. turn the small screw on the board slowly till the 12 a one shows **6.0 v** and the lm2596 shows **5.0 v**
4. take the battery out and write the voltage on the board

## upload the code

you need the arduino ide with the esp32 boards by espressif installed from the boards manager i compiled it with version 2.0.14 so use the same no other library is needed choose `ESP32 Dev Module` as the board

1. open [mac_checker](code/mac_checker/mac_checker.ino) and upload it to the robot esp32 and open the serial monitor at 115200 it prints the address like `{0x24, 0x6F, ...}`
2. open [remote.ino](code/remote/remote.ino) and put that address in `robotAddress` at the top and upload it to the remote esp32
3. open [servo_center.ino](code/servo_center/servo_center.ino) and upload it to the robot esp32 this one is only for the next step
4. after all the servos are centred open [robot.ino](code/robot/robot.ino) and upload it to the robot esp32

if the upload stops at connecting hold the BOOT button on the esp32 till it starts **never keep the usb and the battery connected together**

## centre the servos

every servo has to be in its middle before the leg goes on it otherwise the leg will be at a wrong angle and it can hit the body

1. connect the robot esp32 to the pca9685 with 3.3v to VCC and GND to GND and 21 to SDA and 22 to SCL
2. connect 6 v from the 12 a board to the esp32 VIN and only for this step also to V+ of the pca9685 and join all the minus together
3. plug one servo in channel 0 with the brown wire on the GND side and turn the power on it goes to its middle and stops
4. turn the power off and take the servo out and dont turn its shaft by hand after this
5. do the same for all 12 with one servo at a time
6. take the 6 v wire off V+ bcz it should not be there when all 12 servos are running

## make the legs

make this 4 times the bearings and nuts and bolts are not in the cad so you wont see them in the pictures this is where they sit

in the swing joint from bottom to top it goes m5 bolt head then hip then 625zz then swing arm then second 625zz then m5 nut then a small gap and then the cap which hangs on the shaft of the upside down mg90s the bolt only holds the arm and the cap is what turns it

in the lift joint one side is the servo and the other side is a bearing on the bearing side from outside to inside it goes m3 bolt head then 623zz inside the thigh arm then swing arm then m3 nut in its pocket and on the servo side the thigh plate sits on the shaft with the centre screw the knee is the same but with thigh in place of swing arm and shin in place of thigh

| screws for one leg | how many | where |
|---|:---:|---|
| m4 x 16 and lock nut | 4 | hip to body |
| m5 x 50 and nut | 1 | swing joint |
| 625zz bearing | 2 | swing joint |
| 623zz bearing | 2 | lift and knee |
| m3 x 10 and nut | 2 | through the 623zz bearings |
| m3 x 16 | 4 | 2 in the thigh plate and 2 in the shin plate |
| m3 x 8 | 4 | foot |
| m3 x 30 and nut | 2 | gear motor |
| screws that come with the servos | 10 and 3 centre screws | 4 for each mg996r and 2 for the mg90s |

![making one leg](docs/build/leg_steps.png)

**swing joint**

1. put the 4 m4 bolts in the back plate of the hip now with their heads on the side where the swing arm goes bcz it comes infront of them later
2. press one 625zz in the bottom of the swing arm tower and one from the top till it sits on the step inside
3. keep the swing arm in the hip and push the m5 bolt up from below through the hip and both bearings
4. put a drop of thread glue on the m5 nut and tighten it from the top just till the arm has no play and still turns freely
5. push the cap on the shaft of the centred mg90s with its long side pointing to the side where the body will be when the leg is straight out and fix it with the small centre screw
6. put the mg90s upside down in the top of the hip so the cap goes in its slot in the swing arm and fix it with its 2 screws

**lift joint**

1. put an m3 nut in the pocket inside the swing arm and one in the pocket inside the thigh do this first bcz the servos cover them
2. put the lift servo in the swing arm and fix it with its 4 screws the shaft is at the lower end
3. put the knee servo in the thigh and fix it with its 4 screws the shaft is at the outer end and its wire comes out from the window at that end
4. press a 623zz in the arm of the thigh from the inner side
5. put the m3 x 10 bolt through that bearing into the nut in the swing arm with a drop of thread glue
6. hold the thigh level and push the thigh plate on the servo shaft so its 2 holes come over the holes in the thigh then put 2 m3 x 16 and the centre screw

**knee and wheel**

1. press a 623zz in the arm of the shin from the inner side
2. screw the foot on the shin with 4 m3 x 8 the foot points towards the body
3. put the m3 x 10 bolt through the bearing into the nut in the thigh
4. **turn the shin till the foot points straight down** and then push the shin plate on the knee servo shaft and put 2 m3 x 16 and the centre screw this is the middle of the knee servo and in the picture above the leg is in the wheel position so dont copy that angle
5. solder 2 long wires on the gear motor and fix it with 2 m3 x 30 and nuts and push the wheel on

so with all 3 servos in the middle the leg is straight out from the body and the thigh is level and the foot points down the shaft has teeth so it may not come perfect and the small error gets fixed later in the code

move every joint slowly by hand once before going ahead it should not rub or hit anywhere

## make the body

![making the body](docs/build/body_steps.png)

1. put the power switch in the round hole in the back wall
2. stick the motor driver on the floor near the back with foam tape so no metal under it touches anything
3. put the 2 straps through the slots in the floor and keep the lipo towards the front on top of them dont connect it now the slots are the same 20 mm as the strap so cut the side of the strap a little if it is tight
4. put the 4 bolts of each leg through the side of the body and tighten the lock nuts from inside the mg90s should be on top swing the leg to one side to reach the bolts on the other side
5. bring the wires of each leg in from the window in the side wall and leave them a little loose so the leg can swing
6. screw the esp32 and the pca9685 on the tray with 8 m2.5 x 6 the usb of the esp32 faces the front hole
7. tie the 12 a converter on the back of the tray with zip ties through the slots
8. do the [wiring](#wiring) and take the wires from the floor to the tray through the hole in the middle
9. screw the tray on its 4 posts with 4 m3 x 10
10. put the lid at last with 4 m3 x 8 from the sides of the body the slots in the lid go over the converter

the lipo is below the tray so you have to take the tray out to change it so keep its plug and balance wire where you can reach them

## wiring

### the robot

![wiring of the robot](wiring/dog-wiring.png)

red is plus and black is minus the other colours are signal and motor wires

| from | to | how |
|---|---|---|
| lipo plus | power switch | xt60 plug and thick wire |
| power switch | step down converter IN + | thick wire |
| lipo minus | step down converter IN - | thick wire |
| step down converter OUT + 6 v | red wire of all 12 servos | one wire for each leg and it goes swing then lift then knee |
| step down converter OUT - | black or brown wire of all 12 servos | same way |
| step down converter OUT + 6 v | esp32 VIN and tb6612fng VM | |
| step down converter OUT - | esp32 GND and tb6612fng GND | |
| esp32 3.3v | pca9685 VCC and tb6612fng VCC | |
| esp32 GND | pca9685 GND | |
| esp32 21 | pca9685 SDA | |
| esp32 22 | pca9685 SCL | |
| esp32 25 26 27 | tb6612fng PWMA AIN1 AIN2 | left wheels |
| esp32 32 33 14 | tb6612fng PWMB BIN1 BIN2 | right wheels |
| esp32 13 | tb6612fng STBY | |
| tb6612fng AO1 AO2 | both left motors | same 2 wires for both |
| tb6612fng BO1 BO2 | both right motors | same 2 wires for both |

join the power wires first then the signal wires and cover every joint with heat shrink the thick wire is for the lipo and switch and converter and servo power and the thin one is for the motors

the servo plug has 3 wires so take the red and brown pins out of it and join them to the 6 v wires and leave the orange one in the plug for the pca9685

only the signal wire of each servo goes to the pca9685 and its V+ stays empty bcz 12 servos can pull more than its thin tracks can take

| leg | swing | lift | knee |
|---|:---:|:---:|:---:|
| front left | 0 | 1 | 2 |
| rear left | 3 | 4 | 5 |
| front right | 6 | 7 | 8 |
| rear right | 9 | 10 | 11 |

front is the side where the usb hole is and back is the side with the power switch

### the remote

![wiring of the remote](wiring/remote-wiring.png)

| from | to |
|---|---|
| 3 x 18650 holder plus | power switch then lm2596 IN + |
| 3 x 18650 holder minus | lm2596 IN - |
| lm2596 OUT + 5 v | esp32 VIN |
| lm2596 OUT - | esp32 GND |
| esp32 3.3v | +5V pin of both joysticks |
| esp32 GND | GND of both joysticks and the car side of the slide switch |
| left joystick VRx VRy SW | esp32 34 35 25 |
| right joystick VRx VRy | esp32 32 33 |
| slide switch middle pin | esp32 26 |

for the slide switch put the multimeter on beep and move the knob to CAR the pin that beeps with the middle one is the one that goes to GND the last pin stays empty

### before you turn it on

1. check again that the robot board gives 6.0 v and the remote one gives 5.0 v
2. **the joystick says +5V but connect it to 3.3v** bcz the esp32 pins cant take 5 v
3. **put the 15 a fuse on the lipo plus wire** its not in the drawing but without it nothing stops the current if a wire shorts and a lipo can catch fire
4. with the battery out check with the multimeter on beep that plus and minus are not touching anywhere
5. put the low battery buzzer on the balance plug of the lipo and set it to 3.5 v and stop when it beeps
6. take the battery out before you plug the usb in the esp32
7. charge the lipo only with the lipo charger and dont leave it alone while charging

## make the remote

![inside of the remote](docs/journal/remote_inside.png)

1. put the power switch in the back wall
2. screw the esp32 on the left with 4 m2.5 x 6 and its usb facing the hole in the side
3. screw the lm2596 on the right with 2 m2.5 x 6 it should be set to 5.0 v already
4. screw both joysticks with 4 m2.5 x 6 each and the pins facing the back
5. fix the empty battery holder with 4 m3 x 6
6. put the slide switch under the lid with 2 m2 x 6 and nuts dog is on the left and car is on the right
7. do the wiring from the table above and keep the wires away from the sticks
8. put the cells in the right way as marked in the holder and close the lid with 4 m3 x 12

charge the 18650 cells outside in their own charger

## how to control it

| on the remote | what the robot does |
|---|---|
| hold the left stick button for 0.7 seconds | stands up or sits down |
| slide switch on DOG or CAR | walks or drives |
| left stick | forward and back and turn |
| right stick sideways | side step and only when walking |

nothing moves till you hold the left stick button the small light on the remote esp32 comes on when the robot is getting the messages dont touch the sticks while turning the remote on bcz it is finding their middle

## first test

i have not done this on a real robot yet so go slow and keep your hand near the power switch

1. **keep the robot on a box so no leg touches anything** and keep your fingers away bcz the legs jump when they start
2. turn on the remote first then the robot and see if the light on the remote esp32 comes on
3. keep the switch on DOG and hold the left stick button the thighs should start a little up and then come down till they are level with the feet pointing down
4. if they start down and come up turn it off and change `liftDirection` to -1 in [config.h](code/robot/config.h) and upload again
5. if a leg is a little off change its number in `trim` the 4 rows are front left and rear left and front right and rear right and the 3 numbers are swing and lift and knee in degrees
6. while standing the 2 front feet should be a little forward and the 2 back feet a little back around 14 degrees if its the opposite change `swingDirection`
7. leave the stick and move the switch to CAR each leg should go up and the wheel should come down if the knee turns the other way turn it off quickly and change `kneeDirection`
8. push the left stick forward and all 4 wheels should turn forward if one side is wrong change `leftDirection` or `rightDirection` and if only one motor is wrong swap its 2 wires
9. now keep it on the floor and try only standing then driving then folding and walking at last

## if something is wrong

| problem | check this |
|---|---|
| light on the remote is off | robot is on and its address is right in `robotAddress` |
| light is on but nothing moves | hold the left stick button for 0.7 seconds and check pca9685 VCC and SDA and SCL |
| one servo is dead | its orange wire and channel and its 6 v wire |
| servo shakes or esp32 restarts | battery is low or the 6 v drops or a GND wire is loose |
| robot moves without touching the stick | turn the remote off and on without touching the sticks |
| stick works opposite | change the 1 or -1 of that axis in [remote.ino](code/remote/remote.ino) |
| dog and car are opposite | GND is on the wrong side pin of the slide switch |
| wheels dont turn | they only turn in car mode after all 4 legs are folded then check VM and STBY |
| servo turns but leg slips | centre screw is loose or the printed teeth are gone so print that plate again |

## whats in the folders

| folder | what is in it |
|---|---|
| [cad/dog](cad/dog/) | fusion file and full step file and stl files of the dog |
| [cad/remote](cad/remote/) | same for the remote |
| [code/robot](code/robot/) | code of the robot |
| [code/remote](code/remote/) | code of the remote |
| [code/mac_checker](code/mac_checker/) | shows the address of the robot esp32 |
| [code/servo_center](code/servo_center/) | puts the servos in the middle before making the legs |
| [docs/build](docs/build/) | pictures used in this guide |
| [wiring](wiring/) | pictures and cirkit designer files of both |
| [JOURNAL.md](JOURNAL.md) | how i made it and what all went wrong |

## credits

i got the idea from a yt short of a robot like this the models of the servos and motor and wheel and boards in the cad are downloaded and the wiring is made in [cirkit designer](https://app.cirkitdesigner.com)

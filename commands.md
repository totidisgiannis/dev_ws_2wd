#general

source install/setup.bash 
or source /opt/ros/humble/setup.bash
colcon build --symlink-install


#launch gazebo

ros2 launch robot_2wd launch_sim.launch.py world:=/home/ioannis-totidis/dev_ws_2wd/src/robot_2wd/worlds/obstacles.world 

#teleop_twist keyboard

ros2 run teleop_twist_keyboard teleop_twist_keyboard

#how to find ip
ip a
@ finding row inet 192... brd ... scope global wlan0.  we need the wlan0
@sudo arp-scan --interface=wlo1 --localnet
kai briskoume to ip poy tairiazei

#connecting to raspberry pi

ssh robot_ws@192.168.236.74 (ip from hotspot) code:123456789
10.115.33.74
#connecting to motors 
python3 -m serial.tools.miniterm --echo /dev/ttyACM0 57600

#connecting to Visual studio
code --remote ssh-remote+robot_ws@192.168.1.11

#driving the robot
@at robot terminal
ros2 launch robot_2wd launch_robot.launch.py
@at pc terminal
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args -r /cmd_vel:=diff_cont/cmd_vel_unstamped


ros2 run realsense2_camera realsense2_camera_node --ros-args -p enable_color:=false -p spatial_filter.enable:=true -p temporal_filter.enable:=true




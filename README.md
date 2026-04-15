注：
   如果是SDK4.28 及以上版本，请在 inuros2/CMakeLIsts.txt 打开  _GE428_ 宏定义
   如果是SDK4.30 及以上版本，请在 inuros2/CMakeLIsts.txt 打开  _GE430_ 宏定义

0) sed -i 's/\r//g' *.sh 
1) chmod +x *.sh
2) build.sh
3) run.sh


******************************************************************************
******************************************************************************
0) sed -i 's/\r//g' *.sh 
1) colcon build
2) source install/setup.bash
3) export LD_LIBRARY_PATH=/opt/Inuitive/InuDev/lib/:$LD_LIBRARY_PATH
4) ros2 launch install/inuros2/share/inuros2/launch/Inuros2.launch.py 
5) 另起一个终端 ros2 run rviz2 rviz2
6) add topic 
        深度：/camera/aligned_depth_to_color/image_raw
        RGB：/camera/color/image_raw
        点云：/depth/depth2pc
        设置 Fixed Frame :  camera_link
            点云style: Points
            点云 Color Transformer: AxisColor
7) 多模组时：
   第 4 步的   Inuros2.launch.py  改为：
               Inuros2.service1.py 启动第一个
               Inuros2.service2.py 启动第二个
               或者 
               Inuros2.launch_multi.py 一次启动2个
    
    此处只是示例：如果更多模组，按照此格式加就可以了

注：
   如果是SDK4.28 版本，请在 inuros2/CMakeLIsts.txt 打开  _GE428_ 宏定义
   如果是SDK4.30 版本，请在 inuros2/CMakeLIsts.txt 打开  _GE430_ 宏定义
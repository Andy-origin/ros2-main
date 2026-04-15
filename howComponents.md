1. 把inuros2 安装到系统
   cd install/inuros2
   sudo rsync -a ./  /opt/ros/galactic/
2. 检查是否存在 inuros2 component
   ros2 component types
      inuros2
        inuros2::CInuDevRosNodeFactory
3. 启动 component 容器
    ros2 run rclcpp_components  component_container
      检查启动是否成功
      ros2 component list
       ------> /ComponentManager

4. 启动 inuros2 component
    ros2 component load /ComponentManager  inuros2  inuros2::CInuDevRosNodeFactory
    or:
    ros2 launch inuros2 Inuros2.component.py

    检查inuros2 component 是否启动成功
       ros2 component list
      -------> /ComponentManager
               1  /InuRos
5. 停止 inuros2 component
   ros2 component unload /ComponentManager 1

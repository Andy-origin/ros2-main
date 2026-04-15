import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    ld = LaunchDescription()

    config = os.path.join(
    get_package_share_directory('inuros2'),
    'config',
    'params3.yaml'
    )

    print(config)

    node=Node(
        package = 'inuros2',
        name = 'sensor_node3',
        executable = 'inuros2_camera_node',
        remappings = [
            ('/camera/aligned_depth_to_color/image_raw', '/camera/aligned_depth_to_color/image_raw_3'),
            ('/camera/color/camera_info', '/camera/color/camera_info_3'),
            ('/camera/color/image_raw', '/camera/color/image_raw_3'),
            ('/depth/depth2pc', '/depth/depth2pc_3'),
            ('/features/camera/fisheye/features', '/features/camera/fisheye/features_3'),
            ('/imu/sensor_msgs/Imu', '/imu/sensor_msgs/Imu_3'),
            ('/objectdetection/vision_msgs/Detections', '/objectdetection/vision_msgs/Detections_3'),
            # ('/parameter_events', '/parameter_events_3'),
            ('/pointcloud/sensor/PointCloud2', '/pointcloud/sensor/PointCloud2_3'),
            # ('/rosout', '/rosout_3'),
            ('/sensor_msgs/Image/Fisheye', '/sensor_msgs/Image/Fisheye_3'),
            ('/sensor_msgs/Image/Video/left/camera_info', '/sensor_msgs/Image/Video/left/camera_info_3'),
            ('/sensor_msgs/Image/Video/left/image', '/sensor_msgs/Image/Video/left/image_3'),
            ('/sensor_msgs/Image/Video/right/camera_info', '/sensor_msgs/Image/Video/right/camera_info_3'),
            ('/sensor_msgs/Image/Video/right/image', '/sensor_msgs/Image/Video/right/image_3'),
            ('/sensor_msgs/Image/camera_info', '/sensor_msgs/Image/camera_info_3'),
            ('/slam/sensor_msgs/Path', '/slam/sensor_msgs/Path_3')
        ],
        parameters = [config]
    )
    ld.add_action(node)
    return ld

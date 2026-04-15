/*
 * File - inuros2_node_factory.cpp
 *
 * This file is part of the Inuitive SDK
 *
 * Copyright (C) 2014-2020 Inuitive All Rights Reserved
 *
 */


#include "config.h"
#include "Version.h"
#include "rclcpp/rclcpp.hpp"

//#include <nodelet/nodelet.h>
//#include <pluginlib/class_list_macros.h>


#include "inuros2_node_factory.h"

/**
 * \file inuros2_node_factory.cpp
 *
 * \brief ROS Node Factory
 */

using namespace std::chrono_literals;
namespace __INUROS__NAMESPACE__
{

    CInuDevRosNodeFactory::CInuDevRosNodeFactory(const rclcpp::NodeOptions & node_options)
#if defined(USE_LIFECYCLE_MANAGEMENT)
        : rclcpp_lifecycle::LifecycleNode("InuRos", "/", node_options)
#else
        : rclcpp::Node("InuRos", "/", node_options)
#endif
        , fps(10.0)
        , mRosSensor(nullptr)
        , logger(this->get_logger())
    {
        RCLCPP_INFO_STREAM(logger, "Creating InuRos2 Node factory.");
        Init();
    }

    CInuDevRosNodeFactory::~CInuDevRosNodeFactory()
    {
        RCLCPP_INFO_STREAM(logger," Destorying InuRos2 Node factory.");
    }

    void CInuDevRosNodeFactory::Init()
    {
        RCLCPP_INFO_STREAM(logger,"Initializing InuRos2 Node factory");
        RCLCPP_INFO_STREAM(logger,__INUROS_FUNCTION_NAME__ << ": Version " << version);

        //privNh.param<int>("verbose", mVerbose, 0);
        //RCLCPP_INFO_STREAM(__INUROS_FUNCTION_NAME__ << ": param(verbose)=" << mVerbose);

        /* sensor */

        myNode = rclcpp::Node::make_shared("sensor_node");
        mRosSensor = std::make_shared<CRosSensor>(myNode, fps, "sensor_node");

        InitializeParams();

        callback_handle_ = add_on_set_parameters_callback(std::bind(&CInuDevRosNodeFactory::parametersCallback, this, std::placeholders::_1));

#if !defined(USE_LIFECYCLE_MANAGEMENT)
        if (mRosSensor->connect() || mRosSensor->start_publish())
        {
            throw std::logic_error("CRosSensor");
        }
#endif

        timer_ = create_wall_timer(1s, std::bind(&CInuDevRosNodeFactory::timerCallback, this));

        RCLCPP_INFO_STREAM(logger,"Node factory Init done");

        //mRosSensor->getSensor()->SetProjectorLevel(InuDev::EProjectorLevel::eHigh, InuDev::EProjectors::ePatterns);

    }
    void CInuDevRosNodeFactory::timerCallback()
    {
        mRosSensor->timerCallback();
        mRosSensor->connectionCheckCallback();
        rclcpp::spin_some(myNode);
    }

#if defined(USE_LIFECYCLE_MANAGEMENT)
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn CInuDevRosNodeFactory::on_configure(const rclcpp_lifecycle::State& state)
    {
        int ret = -1;
        RCLCPP_INFO_STREAM(logger, "Node factory function: " << __func__);
        if (mRosSensor)
            ret = mRosSensor->connect();
        return ret != 0 ? rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::FAILURE : rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
    }
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn CInuDevRosNodeFactory::on_activate(const rclcpp_lifecycle::State& state)
    {
        int ret = -1;
        RCLCPP_INFO_STREAM(logger, "Node factory function: " << __func__);
        if (mRosSensor)
            ret = mRosSensor->start_publish();
        return ret != 0 ? rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::FAILURE : rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
    }
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn CInuDevRosNodeFactory::on_deactivate(const rclcpp_lifecycle::State& state)
    {
        RCLCPP_INFO_STREAM(logger, "Node factory function: " << __func__);
        if (mRosSensor)
            mRosSensor->stop_publish();
        return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
    }
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn CInuDevRosNodeFactory::on_cleanup(const rclcpp_lifecycle::State& state)
    {
        RCLCPP_INFO_STREAM(logger, "Node factory function: " << __func__);
        if (mRosSensor)
            mRosSensor->disconnect();
        return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
    }
    rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn CInuDevRosNodeFactory::on_shutdown(const rclcpp_lifecycle::State& state)
    {
        RCLCPP_INFO_STREAM(logger, "Node factory function: " << __func__);
        if (mRosSensor) {
            mRosSensor->stop_publish();
            mRosSensor->disconnect();
            mRosSensor.reset();
        }
        return rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn::SUCCESS;
    }
#endif

    rcl_interfaces::msg::SetParametersResult CInuDevRosNodeFactory::parametersCallback(const std::vector<rclcpp::Parameter>& parameters)
    {
        rcl_interfaces::msg::SetParametersResult result;
        result.successful = true;
        result.reason = "success";

        for (const auto& param : parameters)
        {
            // RCLCPP_INFO_STREAM(logger, "Trying to find param name: " << param.get_name().c_str());

            if (mRosSensor->dynamicParams.find(param.get_name().c_str()) != mRosSensor->dynamicParams.end())
            {
                // RCLCPP_INFO_STREAM(logger, "Recieved parameter name: " << param.get_name().c_str());
                // RCLCPP_INFO_STREAM(logger, "Recieved parameter type: " << param.get_type_name().c_str());
                // RCLCPP_INFO_STREAM(logger, "Recieved parameter value: " << param.value_to_string().c_str());
                mRosSensor->dynamicParams.insert_or_assign(param.get_name(), param);

                if(param.get_name() == "Projector")
                {
                    int projector = mRosSensor->dynamicParams.find("Projector")->second.as_int();
                    RCLCPP_INFO_STREAM(logger, "projector: " << projector);
                    InuDev::EProjectorLevel projectorlevel = InuDev::EProjectorLevel::eHigh;
                    if(projector == 0){
                        projectorlevel = InuDev::EProjectorLevel::eOff;
                    }else if(projector == 1){
                        projectorlevel = InuDev::EProjectorLevel::eLow;
                    }else{
                        projectorlevel = InuDev::EProjectorLevel::eHigh;
                    }

                    mRosSensor->getSensor()->SetProjectorLevel(projectorlevel, InuDev::EProjectors::ePatterns);
                }

                bool exposurechange = false;

                if(param.get_name() == "AutoExposure")
                {
                    exposurechange = true;
                }

                if(param.get_name() == "SensorID")
                {
                    exposurechange = true;
                }

                if(param.get_name() == "ExposureControl")
                {
                    exposurechange = true;
                }

                if(param.get_name() == "Gain")
                {
                    exposurechange = true;
                }

                if(exposurechange)
                {
                    bool autoExposure = mRosSensor->dynamicParams.find("AutoExposure")->second.as_bool();
                    int exposuretime = mRosSensor->dynamicParams.find("ExposureControl")->second.as_int();
                    int sensorID = mRosSensor->dynamicParams.find("SensorID")->second.as_int();
                    double gain = ((double)mRosSensor->dynamicParams.find("Gain")->second.as_int())/10;

                    RCLCPP_INFO_STREAM(logger, "To setting: AutoExposure: " << autoExposure <<
                        " exposuretime: "<< exposuretime<<" sensorID: "<<sensorID<<" Gain: "<<gain);

                    InuDev::CSensorControlParams AEParams;

                    mRosSensor->getSensor()->GetSensorControlParams(AEParams,sensorID);

                    RCLCPP_INFO_STREAM(logger, "Before setting: Auto: " << AEParams.AutoControl <<
                        " exposuretime: "<< AEParams.ExposureTime<<" digital gain : "<<AEParams.DigitalGain<<" analog Gain: "<<AEParams.AnalogGain);

                    if(AEParams.AutoControl && autoExposure) {
                        RCLCPP_INFO_STREAM(logger, " auto exposure !" );
                    }else{

                        AEParams.AutoControl = false;
                        if(autoExposure)
                            AEParams.AutoControl = true;

                        AEParams.AutoControl = autoExposure;
                        AEParams.AnalogGain = gain;
                        AEParams.DigitalGain = gain;
                        AEParams.ExposureTime = exposuretime;

                        mRosSensor->getSensor()->SetSensorControlParams(AEParams,sensorID);

                        mRosSensor->getSensor()->GetSensorControlParams(AEParams,sensorID);

                        RCLCPP_INFO_STREAM(logger, "After setting:  Auto: " << AEParams.AutoControl <<
                        " exposuretime: "<< AEParams.ExposureTime<<" digital gain : "<<AEParams.DigitalGain<<" analog Gain: "<<AEParams.AnalogGain);
                    }
                }
            }
            else
            {
                RCLCPP_INFO_STREAM(logger, "Can't find param with name: " << param.get_name().c_str());
            }
        }
        return result;
    }

    void CInuDevRosNodeFactory::InitializeParams()
    {
       rclcpp::Parameter param;
       getParam("ServiceID", "", param, false, "Device ID support for multiple sensors. empty is default. 1 or 2 can be used for multiple sensors");
       mRosSensor->mServiceID = param.as_string();
       getParam("IP_Address" , "", param, false);
       mRosSensor->mIpAddress = param.as_string();
       getParam("FPS", 15, param, true, "General FPS, Default: -1 (can be overriden for specific channels)");
       mRosSensor->mDeviceParams.FPS = param.as_int();
       getParam("Resolution", 1, param, true, "0 - Default (Full), 1 - Binning, 2 - VerticalBInning, 3 - Full");
       mRosSensor->mDeviceParams.SensorRes = (InuDev::ESensorResolution)param.as_int();
       getParam("RGBResolution", 1, param, true, "0 - Default (Full), 1 - Binning, 2 - VerticalBInning, 3 - Full");
       mRosSensor->mRGBResolution = (InuDev::ESensorResolution)param.as_int();
       getParam("DepthResolution", 1, param, true, "0 - Default (Full), 1 - Binning, 2 - VerticalBInning, 3 - Full");
       mRosSensor->mDepthResolution = (InuDev::ESensorResolution)param.as_int();

       // dynamic params which can be used from other classes
        getParam("RGBChannel", -1, param, true, "-1 - Default, usually 4 or 7");
        getParam("RGBOutputFormat", 3, param, true, "0 - eDefault (eBGRA, or eRGBA on Android), 1 - eRaw , 2 - eBGRA, 3- eRGBA, 4 - eBGR");
        getParam("RGBPostProcessing", 0, param, true, "0 - None, 1 - eRegistered, 2 - eUndistorted, 4 - eGammaCorrect");
        getParam("RGBRegistrationChannel", -1, param, true, "Depth channel to register, Default: -1 (verify that output format is registered)");
        getParam("TrackingCameraInterleaveMode", -1, param, true, "Tracking camera interleave mode: -1 - interleaved, 0 - right, 1 - left");
        getParam("DepthChannel", -1, param, true, "-1 - Default");
        getParam("DepthScale", 1, param, true, "1 - Default");
        getParam("DepthOutputFormat", -1, param, true, "-1 - Default (Depth), 0 - depth, 1 - disparity , 2 - pointcloud, 3- RGB, 4 - registered, 5- Raw");
        getParam("DepthPostProcessing", 255, param, true, "0 - none, 2 - blob , 4 - temporal, 8 - outlier removal, 16 - hole fill, 32 - static temporal, 255 - default as defined by the host");
        getParam("DepthRegistarionChannel", -1, param, true, "RGB channel to register, Default: -1 (verify that output format is registered)");
        getParam("Show_Color", false, param, true, "Show RGB image in depth output");
        getParam("Confidence", -1, param, true, "Depth confidence");
        getParam("PointCloudFormat", 0, param, true, "0 - Default(XYZ) ; 1 - XYZRGBa (with registration)");
        getParam("PointCloudRegistrationChannel", 4, param, true, "RGB channel to register, 0 - IR, 4 - RGB");
        getParam("ConvertPointCloudShortToFloat", true, param, true);
        getParam("ObjectDetectionType", "SSD", param, true, "SSD or YOLOV3");
        getParam("AutoExposure", true, param, true, "Auto Exposure flag On or Off");
        getParam("SensorID", 0, param, true, "Auto Exposure sensor ID");
        getParam("ExposureControl", 3500, param, true, "Exposure value (if AutoExposure is off)");
        getParam("Gain", 30, param, true, "Gain value (if AutoExposure is off)");
        getParam("UseROI", false, param, true, "Use ROI in Auto Exposure");
        getParam("ROITopLeftX", 0, param, true);
        getParam("ROITopLeftY", 0, param, true);
        getParam("ROIBottomRightX", 0, param, true);
        getParam("ROIBottomRightY", 0, param, true);
        getParam("PCLRGBChannelID", -1, param, true);
        getParam("PCLOutputFormat", 0, param, true);
        getParam("SLAMPathSize", -1, param, true);

        getParam("Simplify_2", true, param, true, "Simplify 2");

        // Temporal_Filter
        getParam("Temporal_Filter_ROS", false, param, true);
        getParam("Temporal_Filter_SDK", false, param, true);

        // Temporal2_Filter
        getParam("Temporal2_Filter_ROS", false, param, true);
        getParam("Temporal2_Filter_alpha", 40, param, true);
        getParam("Temporal2_Filter_delta", 20, param, true);

        // Edge_preserve_Filter
        getParam("Edge_Preserve_ROS", false, param, true);
        getParam("Edge_Preserve_alpha", 40, param, true);
        getParam("Edge_Preserve_delta", 20, param, true);

        // Hole_Fill_Filter
        getParam("Hole_Fill_Filter_ROS", false, param, true);
        getParam("Hole_Fill_Filter_SDK", false, param, true);
        // Passthrough_Filter
        getParam("Passthrough_Filter_ROS", false, param, true);
        getParam("Passthrough_Filter_SDK", false, param, true);

        // Outlier_Remove_Fitler
        getParam("Outlier_Remove_Fitler_ROS", false, param, true);
        getParam("Outlier_Remove_Fitler_SDK", false, param, true);

        getParam("Temporal_BufferFrames", 6, param, true);
        getParam("Temporal_ProcessAllPixel", false, param, true);
        getParam("Temporal_Threads", 1, param, true);

        // PT_zmin
        getParam("PT_zmin", 40, param, true);
        getParam("PT_zmax", 1000, param, true);
        getParam("PT_xmin", -1, param, true);
        getParam("PT_xmax", -1, param, true);
        getParam("PT_ymin", -1, param, true);
        getParam("PT_ymax", -1, param, true);

        // OR_percent
        getParam("OR_percent", 10, param, true);
        getParam("OR_min_dist", 35, param, true);
        getParam("OR_max_remove", 50, param, true);

        // Hole fill
        getParam("HF_maxradius", 25, param, true);
        getParam("HF_maxsize", 2500, param, true);
        getParam("HF_maxheight", 300, param, true);


        // PCOrder
        getParam("PC_ordered", false, param, true);
        getParam("PC_scale", 1, param, true);

        // ativate depth 2 point cloud
        getParam("Dept2PcSupportted", false, param, false);

        // Projector ON or OFF (0:OFF, 1:ON)
        getParam("Projector",1,param,true);

        //DPE setting
        getParam("DPESetting", false, param, false, "Use DPE setting files");
        mRosSensor->mDPESetting = param.as_bool();
        getParam("DPEConfigDir", "", param, false, "DPE config files Directory");
        mRosSensor->mDPEDir = param.as_string();
        getParam("DPEConfigFile", "", param, false, "DPE config files Directory");
        mRosSensor->mDPEFile = param.as_string();
    }

    template<typename T> void CInuDevRosNodeFactory::getParam(std::string iParamName, T iDefaultValue, rclcpp::Parameter& oValue, bool iIsDynamic, std::string iDescription)
    {
        rcl_interfaces::msg::ParameterDescriptor descriptor;
        descriptor.read_only = !iIsDynamic;
        descriptor.description = iDescription;
        if (mRosSensor->dynamicParams.find(iParamName) == mRosSensor->dynamicParams.end())
        {
            declare_parameter(iParamName, rclcpp::ParameterValue(iDefaultValue), descriptor);
            if (get_parameter(iParamName, oValue))
            {
                RCLCPP_INFO_STREAM(logger, " ===NodeFactory=== : " << iParamName << " = " << oValue);
                mRosSensor->dynamicParams.insert(std::make_pair(iParamName, oValue));
            }
            else
            {
                RCLCPP_WARN_STREAM(logger, "Failed to load param: " << iParamName);
            }
        }
        else
        {
            oValue = mRosSensor->dynamicParams.find(iParamName)->second;
        }
    }
}

RCLCPP_COMPONENTS_REGISTER_NODE(inuros2::CInuDevRosNodeFactory)

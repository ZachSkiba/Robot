# ============================================================
# 6DOF Robot Arm - ROS2 Humble + MoveIt2 Dev Container
# Production-Ready, USB & GUI Safe
# ============================================================

FROM osrf/ros:humble-desktop

SHELL ["/bin/bash", "-lc"]

ENV DEBIAN_FRONTEND=noninteractive
ENV ROS_DISTRO=humble
ENV ROS_WS=/workspace/Robot
ENV LANG=C.UTF-8
ENV LC_ALL=C.UTF-8

# ------------------------------------------------------------
# 1. System Essentials & Robotics Tools
# ------------------------------------------------------------
RUN apt-get update --fix-missing && apt-get install -y --no-install-recommends \
    sudo git git-lfs curl wget build-essential cmake pkg-config \
    ccache \
    python3-pip python3-venv python3-numpy python3-opencv python3-colcon-common-extensions \
    python3-rosdep python3-vcstool python3-argcomplete \
    udev usbutils mesa-utils libgl1-mesa-dri libgl1-mesa-glx \
    tio teensy-loader-cli \
    ros-humble-moveit \
    ros-humble-ros2-control \
    ros-humble-ros2-controllers \
    ros-humble-xacro \
    ros-humble-joint-state-publisher-gui \
    ros-humble-ros-gz \
    ros-humble-ros-gz-bridge \
    ros-humble-tf2-tools \
    ros-humble-rmw-cyclonedds-cpp \
    ros-humble-foxglove-bridge \
    ros-humble-plotjuggler-ros \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

# ------------------------------------------------------------
# 2. Isolated Python Development Tools
# Keep pip packages separate from ROS system Python and cv_bridge.
# ------------------------------------------------------------
COPY .devcontainer/requirements-python.txt /tmp/requirements-python.txt
RUN python3 -m venv /opt/robot-tools-venv \
    && /opt/robot-tools-venv/bin/python -m pip install --no-cache-dir --upgrade pip==26.2.1 setuptools==79.0.1 wheel==0.48.0 \
    && /opt/robot-tools-venv/bin/python -m pip install --no-cache-dir platformio==6.2.0 \
    && /opt/robot-tools-venv/bin/python -m pip install --no-cache-dir -r /tmp/requirements-python.txt \
    && /opt/robot-tools-venv/bin/python -m pip install --no-cache-dir black \
    && rm /tmp/requirements-python.txt

ENV PATH="/opt/robot-tools-venv/bin:${PATH}"

# ------------------------------------------------------------
# 3. Create non-root devuser
# ------------------------------------------------------------
ARG USERNAME=devuser
ARG USER_UID=1000
ARG USER_GID=$USER_UID

RUN groupadd --gid $USER_GID $USERNAME \
    && useradd --uid $USER_UID --gid $USER_GID -m $USERNAME \
    && usermod -aG sudo,dialout $USERNAME \
    && echo "$USERNAME ALL=(root) NOPASSWD:ALL" > /etc/sudoers.d/$USERNAME \
    && chmod 0440 /etc/sudoers.d/$USERNAME

# ------------------------------------------------------------
# 4. Initialize rosdep
# ------------------------------------------------------------
RUN if [ ! -f /etc/ros/rosdep/sources.list.d/20-default.list ]; then rosdep init; fi


USER $USERNAME

# ------------------------------------------------------------
# 4. Install Codex CLI and Initialize rosdep
# ------------------------------------------------------------
RUN curl -fsSL https://chatgpt.com/codex/install.sh | sh

ENV PATH="/home/devuser/.local/bin:${PATH}"

RUN rosdep update

# ------------------------------------------------------------
# 5. ROS Sourcing Automation
# ------------------------------------------------------------
RUN echo "source /opt/ros/$ROS_DISTRO/setup.bash" >> ~/.bashrc \
    && echo "export PATH=$HOME/.local/bin:$PATH" >> ~/.bashrc \
    && echo "if [ -f /workspace/Robot/install/setup.bash ]; then source /workspace/Robot/install/setup.bash; fi" >> ~/.bashrc \
    && echo "export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp" >> ~/.bashrc

# ------------------------------------------------------------
# 6. Workspace Setup
# ------------------------------------------------------------
USER root
RUN mkdir -p /workspace/Robot /workspace/Robot/build /workspace/Robot/install /workspace/Robot/log \
    && chown -R $USERNAME:$USERNAME /workspace/Robot

WORKDIR /workspace/Robot
USER $USERNAME

CMD ["/bin/bash"]
#nice

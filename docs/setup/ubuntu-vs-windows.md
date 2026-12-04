# Ubuntu vs. Windows — Development Environment Notes

This is a qualitative setup comparison, not a benchmark or a real-time/safety assessment. Host operating-system choice does not guarantee deterministic communication, motion timing, simulation fidelity, or safe hardware operation. Confirm current project prerequisites in the [software setup guide](software-setup.md).

## Ubuntu vs. Windows Comparison

Operating System & Base Tools Feature | Ubuntu Setup | Windows-Only Setup
--- | --- | ---
Compatibility with ROS2 / Gazebo | Fully supported. ROS2 Humble, Gazebo Fortress, and ROS-Gazebo bridges are designed for Ubuntu. | Partial/experimental. ROS2 can run on Windows, but Gazebo support is limited. You may need WSL2 or other workarounds. Some features (real-time simulation, plugins) may fail.
Python & MATLAB integration | Easy. You control Python version; virtual environments are native. MATLAB Engine for Python works seamlessly. | Works, but sometimes requires path tweaking. MATLAB Engine + ROS2 is not officially supported on Windows.
Docker / Dev Containers | Full support, can run ROS2 + Gazebo inside container safely. | Docker Desktop works, but GPU acceleration for Gazebo is tricky. Dev containers can run but may require WSL2 + GPU passthrough.
USB / MCU access (Teensy / ESP32) | Device permissions and tool support depend on the host setup. | Device drivers and, under WSL2, USB passthrough may require configuration. Host USB access does not establish a safe or deterministic control loop.

Simulation (Gazebo / ROS2) Feature | Ubuntu | Windows
--- | --- | ---
Gazebo / Ignition Simulator | Support and performance depend on the selected simulator, versions, graphics drivers, and plugins. | Support and performance depend on the selected simulator, versions, graphics drivers, and plugins; WSL2 may require graphics configuration.
ROS2 nodes + bridges | Verify package and bridge support for the selected ROS 2 and simulator versions. | Verify package and bridge support for the selected ROS 2 and simulator versions and Windows/WSL2 configuration.
Control timing | Host scheduling and simulation timing are not hard-real-time guarantees. Measure the selected controller and communication path. | Host scheduling and simulation timing are not hard-real-time guarantees. Measure the selected controller and communication path.

MCU / PlatformIO Integration Feature | Ubuntu | Windows
--- | --- | ---
PlatformIO IDE | Tool and device access depend on host permissions and board support. | Tool and device access depend on drivers; WSL2 USB passthrough may require setup.
Real-time loop | A host operating system does not guarantee MCU loop timing or USB latency. Measure on the selected hardware. | A host operating system does not guarantee MCU loop timing or USB latency. Measure on the selected hardware.

Development Workflow Feature | Ubuntu | Windows
--- | --- | ---
Virtual Environment / Python | Native, safe, reproducible. | Works but path issues can arise. Conflicts with system Python more likely.
Docker / Dev Container | Fully functional; isolates ROS2, Python, and MATLAB dependencies. | Limited support. WSL2 required for Linux containers, GPU support tricky.
Multi-developer collaboration | Easy with Dev Container + Git + Live Share. | Works, but containers may behave differently per Windows host.

Safety / Risk Aspect | Ubuntu | Windows
--- | --- | ---
System stability | Depends on versions, drivers, configuration, and workload. | Depends on versions, drivers, configuration, and workload.
Hardware testing | Requires independent risk controls and staged validation; a supported host does not make testing safe. | Requires independent risk controls and staged validation; a supported host does not make testing safe.
Networking / ROS2 domains | Easy to isolate. | Works, but Windows firewall rules sometimes interfere.

Summary Factor | Ubuntu Setup | Windows-Only Setup
--- | --- | ---
Ease of ROS2/Gazebo integration | Excellent | Partial / unstable
MCU USB access | Setup-dependent; timing must be measured | Setup-dependent; WSL2 passthrough adds configuration
MATLAB + Python workflow | Seamless | Requires tweaks
Docker / Dev Container | Full isolation | WSL2-dependent, GPU tricky
Simulation fidelity / performance | Depends on simulator, graphics, and workload | Depends on simulator, graphics, and workload
Safety for hardware bring-up | Requires a hazard review and controlled tests | Requires a hazard review and controlled tests

## Verdict

Ubuntu setup: Often provides the most direct support for ROS 2 distributions that target Ubuntu. Confirm exact package and simulator support for the versions in use.

Windows-only: Can support development, but ROS 2, simulator, container, graphics, and USB workflows vary by version and may require WSL2 or other setup. Validate the chosen workflow rather than inferring control timing from the host.

Bottom line: Choose the host based on required tool and device support. Neither Ubuntu nor Windows alone establishes real-time behavior, simulation accuracy, or safe hardware bring-up.

---

## Cost, Trade-Offs, and Why Ubuntu

This section covers costs, trade-offs, and why Ubuntu specifically.

### Cost

**Software:**

Item | Cost / Notes
--- | ---
Ubuntu 22.04 LTS | Free, open-source
ROS2 Humble | Free, open-source
Gazebo / Ignition Fortress | Free, open-source
Docker | Free
PlatformIO | Free
Python & libraries (NumPy, SciPy, Matplotlib, PySerial) | Free
MATLAB | Paid (unless your university provides a license). MATLAB Engine for Python requires MATLAB installed.

**Hardware:**

For now, you don’t need to buy hardware - simulation works fully on software.

Later, the Teensy 4.1, stepper motors, encoders, drivers, and power supply are extra costs (hundreds of dollars depending on quality).

**Summary:** Software costs = $0 if you skip MATLAB or use trial/university license. Hardware costs = variable.

### Why Ubuntu (22.04 LTS) vs. “other Linux”

- **Long-Term Support (LTS):**  
Ubuntu 22.04 LTS has standard security maintenance through 2027, with lifecycle details subject to Ubuntu policy. Verify current support dates and required package versions.
Other distributions have different release and package policies; verify ROS 2 and simulator compatibility for the chosen versions.

- **ROS2 & Gazebo Compatibility:**  
ROS2 Humble officially targets Ubuntu 22.04.  
Package managers, dependencies, and tutorials assume Ubuntu. Other Linux distros may require manual dependency fixes, which can take days.

- **Community / Documentation:**  
Most robotics tutorials, ROS2 documentation, and PlatformIO guides assume Ubuntu.  
Easier to troubleshoot errors.

- **Package Management:**  
Ubuntu uses apt, which is simple and predictable.  
Other Linux distros may use dnf, pacman, or zypper, making dependency management trickier.

### Negatives / Downsides of Ubuntu

- **Partitioning / dual-boot risk:** Partition changes carry a risk of data loss. Back up important data before making changes.
- **Learning curve:** You’ll need to learn basic Linux commands (apt, bash, chmod, source) to navigate ROS2/Gazebo properly.  
- **MATLAB + GPU:** MATLAB GPU toolboxes may need extra NVIDIA drivers setup.  
- **Less “polished” GUI experience than Windows:** For people used to Windows, Ubuntu may feel less intuitive at first.  
- **Hardware drivers:** Some Wi-Fi, sound, or printer drivers may require manual installation.

### Bottom Line
Ubuntu 22.04 LTS = industry standard for robotics, zero licensing cost, maximum compatibility, most stable.  
Other Linux distributions = possible but require extra maintenance and troubleshooting.  
Windows-only = fine for coding and light simulation, but not reliable for hardware communication, Gazebo simulation, or real-time PID loops.  

For a professional, reproducible robotics setup, Ubuntu is the safest bet.

---

## VM First, Then Dual-Boot

You can start with a virtual setup for all development and simulations, then switch to a proper dual-boot Ubuntu installation later for hardware bring-up. Here’s how to plan it:

**Phase 1 - Start on a Virtual System**

**Setup:**

- Install Ubuntu 22.04 LTS inside a VM (VirtualBox or VMware) on your Windows machine.  
- Install only the Python, ROS 2, simulator, PlatformIO, and Docker versions supported by the selected project workflow.

**Use this for:**

- Writing and testing Python scripts for motion planning.  
- Running MATLAB → Python simulations.  
- Building and debugging ROS2 nodes.  
- Simulating the 6‑DOF arm in Gazebo (expect slower 3D rendering).  

No hardware needed yet - everything is software-only.

**Advantages:**

- Avoids repartitioning, but does not eliminate the need for backups or careful configuration.
- Both partners can use the same VM image to ensure identical environments.  
- You can push/pull code using Git safely.

**Phase 2 - Switch to Dual-Boot Ubuntu**

**When to switch:**

- Once you have real hardware: Teensy 4.1, encoders, motors, and drivers.  
- If measured simulator performance or required device access is insufficient in the VM.

**What changes:**

- Move all your VM setup scripts/configs to native Ubuntu.  
- Verify USB access and PlatformIO can flash the Teensy.  
- Native GPU access may improve simulator performance; verify with the selected workload.
- Native USB access may simplify device setup; it does not guarantee deterministic MCU communication or control timing.

**Transition tips:**

- Keep your VM as a backup - you can always test scripts there before running on real hardware.  
- Use Git to migrate all code, configs, and URDFs.  
- Reinstall Docker and VS Code extensions in native Ubuntu - container configs usually transfer with minor changes.  
- Keep the Python venv or recreate it with the same versions to ensure consistency.

**Bottom Line**  

Start in a VM if it meets the project's development needs. Validate simulator performance and device passthrough before relying on them.

Hardware bring-up still requires staged integration, risk controls, and validation; it cannot be reduced to verification and tuning based on the development environment alone.

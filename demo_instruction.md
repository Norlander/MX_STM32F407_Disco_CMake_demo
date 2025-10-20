# Instruction for how to run this STM32CubeIDE for VS Code demo project

## Agenda
- Project creation / import
- Building
- Editing
- Debug
- Version control
- Updating the environment
- Tasks and automation


## Project creation / import
- Create a new project with STM32CubeMX
- Create a new empty CMake project in VS Code
- Clone a Git project
- ~~Start from CLI~~
- ~~Migrate your STM32CubeIDE (Eclipse) based project into VS Code~~
 

## Building
- Select the build context
- Editor and build sync
- Building the project
- Change build preset
- CMake orientation
- Add your own files / defines / includes
- Change a compiler settings
- Change compiler (bundle-lock + preset)
- See MX contributed source code


## Editing
- VS Code website...


## Debug
- Update the ST-LINK firmware
- Quick debug cycle
- Debug views
- Customizing launch.json files
- Additional advanced debug views


## Version control
- Initialize a git repo
- Commit your changes
- Compare commits


## Updating the environment
- VS Code extensions
- Bundles (GUI + CLI)
- Device support


## Tasks and automation
- Quick flash and reset
- Remote debug


Issues I encounter: 
- build] /Users/mattias/Library/Application Support/stm32cube/bundles/gnu-tools-for-stm32/13.3.1+st.9/bin/../lib/gcc/arm-none-eabi/13.3.1/../../../../arm-none-eabi/bin/ld: warning: MX_STM32F407_Disco_CMake_demo.elf has a LOAD segment with RWX permissions
- RTOS proxy error management is not caught well by DAP (in my case due to port 60000 not available on my Mac):
    > RTOS proxy: Loading RTOS driver... RTOS proxy: FreeRTOS
    > RTOS proxy: Failed listen for incoming connections on port: 60000
    > RTOS proxy: Proxy stopped with errors.
    > RTOS proxy: /Users/mattias/Library/Application Support/stm32cube/bundles/rtos-proxy/0.17.0+st.3/bin/RtosProxy has exited with code 255
    No reason to continue to launch ST-LINK GDB server. Why not just catch this error and abort?
    The issue right now is that I have scroll up in the debug log before I find this issue... 
    The error message is hidden by ST-LINK GDb server launch log output...
- First attempt to launch debug with RTOS proxy --> Crash. Had to push the board RESET button to solve...
- When enabling the RTOS proxy the lock-files are updated. Does this new entry make sense?
       "name": "gnu-tools-for-stm32",
      "version": "13.3.1+st.9",
      "platform": "darwin",
      "selected_by": [
        {
          "name": "gnu-tools-for-stm32",
          "version": "13.3.1+st.9"
        },
        {
          "name": "gnu-tools-for-stm32",
          "version": ">=10.3.1"
        }
      ]
    },
-
### Installation Instructions
***

This installation guide is setup for an install using VSCode + github + git. As such, a [Github account](https://github.com/signup) will be required. Alternate configurations using different code editors, software-hosting platforms, and version control managers will work, but as of now we only provide documentation on setting up this configuration, as it is arguably the most widely-used and easiest to setup.
Currently, we only provide only detailed instructions for Windows users.

## Installing VSCode
>[!CAUTION]
>These steps are from Windows installation, MacOS users may need to adapt some names for Mac apps.

1. Create a [Github account](https://github.com/signup)
2. Follow [this link](https://code.visualstudio.com/download) for download options
3. Install the setup program for you
4. Open the setup program and install VSCode
5. Once installed, open it and click "sign in through Github"
6. Sign in with your Github information

## Installing git
>[!CAUTION]
>These steps are from Windows installation, MacOS users may need to adapt some names for Mac apps.

1. Follow [this link](https://git-scm.com/install/windows) for download options
2. Install the setup program for you
3. Open the setup program and install git
   -When prompted with the questions, go slowly.
   -Ensure you pick to use VSCode as your default, *not* Vim or VSCode insiders edition
4. Open VSCode
5. Go to "Terminal"
6. Select "New terminal"
7. Run `git --version`
   
   - If it returns something, then you're all set!
   
   - If an error is returned, try restarting VSCode or using system Powershell. Troubleshoot through the community and ensure you followed the steps.

## Installing the template for your own repo
>[!CAUTION]
>These steps are from Windows installation, MacOS users may need to adapt some names for Mac apps.

### Method 1: Using the Github CLI
 - This method is slightly more advanced than the other two, but it requires the least amount of steps
1. Create a [github account](https://github.com/signup) if you haven't already
2. Download and install the [Github CLI](https://cli.github.com/). The easiest installation method is via `Windows - Download MSI` in the dropdown menu.
3. Create a folder for the repository to live in.
4. Run `gh repo fork Jacob-Calhoun/VexV5-Pros-Lemlib-Template`
5. You should be prompted to clone the repository. Type 'Y' and hit enter. If not, run 'gh repo clone [your_username]/VexV5-Pros-Lemlib-Template'
6. Run `git remote remove upstream`
7. You should be all set. You can verify by running `git remote -v` and ensuring YOUR username is the origin, and running `git status` to ensure the repository is recognized by git.

### Method 2: Installing the .zip folder and making your own repo
1. Create a [github account](https://github.com/signup) if you haven't already
2. Go to "My repositories"
3. Click "Create"
4. Give whatever name desired, turn off README option
5. A UI should appear with a link to copy for creating a repo
6. Go to [the repository](https://github.com/Jacob-Calhoun/VexV5-PROS-Lemlib-Template.git) in another tab
7. Click the code dropdown
8. Select "Local"
9. Click "Download ZIP"
10. Drag the .zip folder to your desired location
11. Unzip/Extract the .zip folder and delete the .zip
12. Rename the folder
13. Go to VSCode and make sure no folder/files are open
14. Click "file" and click "Open folder"
15. Select the extracted folder and click "open folder"
16. Go to "Terminal" and click "New terminal"
17. Type `git init` into the terminal and hit enter
18. Type `git remote add origin [paste your repo link here]` and hit enter
19. Type `git add .` and hit enter
20. Type `git commit -m "Start of project"` and hit enter
21. Type `git branch -M main` and hit enter
22. Type `git push -u origin main --force` and hit enter

### Method 3: Cloning the repo and changing the origin to your repo
1. Create a [github account](https://github.com/signup) if you haven't already
2. Go to "My repositories"
3. Click "Create"
4. Give whatever name desired, turn off README option
5. A UI should appear with a link to copy for creating a repo
6. Open [the repository](https://github.com/Jacob-Calhoun/VexV5-PROS-Lemlib-Template.git) in another tab
7. Click the code dropdown
8. Select "Local"
9. Click to copy the link
10. Go to VSCode and make sure no folder/files are open
11. Go to terminal and click "New terminal"
12. Type `cd [desired file location]` and hit enter
    - Ensure that it is somewhere convenient
    - An example could be `C:/Users/[your name]`
    - An easy way to get this is to open the file explorer app and then copy the address bar at the top
13. Type `git clone -b main --single-branch [copied repo link here]` and hit enter
14. Type `cd VexV5-PROS-Lemlib-Template` and hit enter
15. Go to "file" and click "Open folder"
16. Select the repo folder and click "open folder"
17. Go to your repo in your browser
18. Copy the link offered to you
19. Go to VSCode again
20. Go to the terminal and type `Remove-Item -Recurse -Force .git` and hit enter
21. Type `git init` and hit enter
22. Type `git remote add origin [your repo link]` and hit enter
23. Type `git add .` and hit enter
24. Type `git commit -m "Start of project"` and hit enter
25. Type `git branch -M main` and hit enter
26. Type `git push -u origin main --force` and hit enter

## Installing required/desired extensions:
1. Looking at the sidebar of VSCode, select the square of 4 blocks labeled "extensions"
2. Search for the following listed extensions
### Required:
1. Lemlib Extension Pack
### Desired:
1. Better C++ Syntax
2. Clangd
3. Symbolizer for VEX V5
4. Material Icon Theme

## Installing the required PROS CLI & Toolchain
1. Please follow [this link](https://pros.cs.purdue.edu/v5/getting-started/index.html#installation-guides) and select your platform for complete instructions
2. Open terminal once more and run `pros build-compile-commands`
3. Once those directions are followed, please close the folder and then VSCode itself
4. Reopen both, everything should begin working

>[!CAUTION]
>Currently, there can be issues where clangd says things are wrong and highlights them red, it CAN be incorrect. If you are unsure about clangd's error message, type `pros build` into your terminal and see if you get an error. If not, your code is fine.

const { app, BrowserWindow, ipcMain } = require('electron'); 
const { spawn } = require('child_process');
const path = require('path');
const cppApp = spawn('./a.exe');


const createWindow = () => {
  const win = new BrowserWindow({
    width: 800,
    height: 600,
    webPreferences: {
      nodeIntegration: false  ,
      preload: path.join(__dirname, 'preload.js') 
    }
  })

  win.loadFile('index.html')
    cppApp.stdout.on('data', (data) => {
        const lines = data.toString().split('\n');
        lines.forEach(line => {
            if (line.trim()) {
                win.webContents.send('from-cpp', line.trim());
            }
        });
    });

}



ipcMain.on('to-cpp', (event, data) => {
  cppApp.stdin.write(data + "\n");
});

app.whenReady().then(() => {
  createWindow()
})

app.on('window-all-closed', () => {
  cppApp.kill();
  if (process.platform !== 'darwin') app.quit();
});


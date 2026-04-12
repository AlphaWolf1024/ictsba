

//the indexhtml is sandboxed from the main.js, which makes communication with the cpp backend unpossible
//use bridge to do communication between frontend and the mainjs

const { contextBridge, ipcRenderer } = require('electron');

contextBridge.exposeInMainWorld('cppBridge', {
  send: (data) => ipcRenderer.send('to-cpp', data),
  onResponse: (callback) => ipcRenderer.on('from-cpp', (event, value) => callback(value))
});
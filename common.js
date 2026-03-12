const APPID = "e9c84d9c322048178866142a18973244"

function saveToken(token){
localStorage.setItem("giz_token", token || "")
}

function getToken(){
return localStorage.getItem("giz_token") || ""
}

function saveUserInfo(user){
localStorage.setItem("giz_user", JSON.stringify(user || null))
}

function getUserInfo(){
try{
const text = localStorage.getItem("giz_user")
return text ? JSON.parse(text) : null
}catch(_){
return null
}
}

function clearAuth(){
saveToken("")
saveUserInfo(null)
}

function pickUid(data, fallbackUsername){
if(data && data.uid){
return data.uid
}
if(data && data.id){
return data.id
}
if(data && data.user_id){
return data.user_id
}
return fallbackUsername || ""
}

function saveCurrentDevice(device){
localStorage.setItem("giz_device", JSON.stringify(device || null))
}

function getCurrentDevice(){
try{
const text = localStorage.getItem("giz_device")
return text ? JSON.parse(text) : null
}catch(_){
return null
}
}

async function apiRequest(url, options = {}){
const token = getToken()
const headers = Object.assign({}, options.headers || {}, {
"X-Gizwits-Application-Id": APPID
})
if(token){
headers["X-Gizwits-User-token"] = token
}

const response = await fetch(url, Object.assign({}, options, { headers }))
const data = await response.json()
return data
}

function resolveWsUrlFromDevice(device){
if(!device || !device.host){
return ""
}
if(device.wss_port){
return `wss://${device.host}:${device.wss_port}/ws/app/v1`
}
if(device.ws_port){
return `ws://${device.host}:${device.ws_port}/ws/app/v1`
}
return ""
}

class GizWsClient {
constructor(options){
this.device = options.device
this.uid = options.uid
this.token = options.token
this.heartbeatIntervalSec = options.heartbeatIntervalSec || 30
this.p0Type = options.p0Type || "attrs_v4"
this.autoSubscribe = options.autoSubscribe !== false
this.onOpen = options.onOpen || function(){}
this.onClose = options.onClose || function(){}
this.onError = options.onError || function(){}
this.onMessage = options.onMessage || function(){}
this.ws = null
this.pingTimer = null
this.loggedIn = false
}

connect(){
const url = resolveWsUrlFromDevice(this.device)
if(!url){
throw new Error("设备缺少 WebSocket 地址信息")
}
this.ws = new WebSocket(url)
this.ws.onopen = () => {
this.onOpen()
this.send({
cmd: "login_req",
data: {
appid: APPID,
uid: this.uid,
token: this.token,
p0_type: this.p0Type,
heartbeat_interval: this.heartbeatIntervalSec,
auto_subscribe: this.autoSubscribe
}
})
this.startHeartbeat()
}
this.ws.onmessage = (evt) => {
let message = null
try{
message = JSON.parse(evt.data)
}catch(_){
return
}
if(message && message.cmd === "login_res"){
this.loggedIn = !!(message.data && message.data.success)
}
this.onMessage(message)
}
this.ws.onerror = (err) => {
this.onError(err)
}
this.ws.onclose = () => {
this.loggedIn = false
this.stopHeartbeat()
this.onClose()
}
}

startHeartbeat(){
this.stopHeartbeat()
const intervalMs = Math.min(Math.max(this.heartbeatIntervalSec, 5), 180) * 1000
this.pingTimer = setInterval(() => {
this.send({ cmd: "ping" })
}, intervalMs)
}

stopHeartbeat(){
if(this.pingTimer){
clearInterval(this.pingTimer)
this.pingTimer = null
}
}

send(payload){
if(!this.ws || this.ws.readyState !== WebSocket.OPEN){
return false
}
this.ws.send(JSON.stringify(payload))
return true
}

disconnect(){
this.stopHeartbeat()
if(this.ws && this.ws.readyState < WebSocket.CLOSING){
this.ws.close()
}
this.ws = null
this.loggedIn = false
}
}

function createGizWsClient(options){
return new GizWsClient(options)
}

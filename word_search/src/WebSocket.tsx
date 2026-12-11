const ws = new WebSocket("ws://127.0.0.1:1234");

function webSocket(): Promise<WebSocket> {
  if (ws.readyState === WebSocket.OPEN) {
    return Promise.resolve(ws);
  } else if (ws.readyState !== WebSocket.CONNECTING) {
    return Promise.reject(new Error("Websocket cannot open."));
  }
  return new Promise((resolve, reject) => {
    ws.addEventListener("open", () => resolve(ws), { once: true });
    ws.addEventListener("error", (err) => reject(err), { once: true });
  });
}

ws.onopen = () => {
  console.log("connected");
};

// handles responses from the cpp server
ws.onmessage = (event) => {
  console.log(JSON.parse(event.data));
};

export async function send_when_ready(data: string) {
  let ws = await webSocket();
  ws.send(data);
}

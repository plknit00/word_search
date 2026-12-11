import React from "react";
import logo from "./logo.svg";
import "./App.css";
import { WordGridComponent } from "./WordGridComponent";

const ws = new WebSocket("ws://127.0.0.1:1234");

ws.onopen = () => {
  console.log("connected");
  let grid_req = {
    message_type: "create_grid_request",
    rows: 5,
    cols: 5,
  };
  console.log(JSON.stringify(grid_req));
  ws.send(JSON.stringify(grid_req));
};

// handles responses from the cpp server
ws.onmessage = (event) => {
  console.log(JSON.parse(event.data));
};

function Header() {
  return (
    <div className="Header">
      <h1>Word Search</h1>
    </div>
  );
}

function Body() {
  let [state, updateState] = React.useState("Theme");
  return (
    <div
      className="Body"
      onClick={() => {
        updateState("THEME");
        ws.send("hello remy");
      }}
    >
      <h1>{state}</h1>
    </div>
  );
}

function App() {
  return (
    <div className="App">
      <Header />
      <Body />
      <WordGridComponent />
    </div>
  );
}

export default App;

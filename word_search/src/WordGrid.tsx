import React from "react";
import { Coordinate } from "./Coordinate";
import { DictionaryHook } from "./Dictionary";
import { send_when_ready } from "./WebSocket";

export interface WordGrid {
  rows: number;
  cols: number;
  getLetter: (coord: Coordinate) => string;
  confirmWordIfFound: (word: string) => boolean;
  confirmTiles: (coordList: Coordinate[]) => void;
  isConfirmed: (coord: Coordinate) => boolean;
}

interface Cell {
  letter: string;
  containedInFoundWord: boolean;
}

export function WordGridHook(): WordGrid {
  let rows = 0;
  let cols = 0;
  let [wordGrid] = React.useState<Cell[][]>([]);
  let dict = DictionaryHook();

  React.useEffect(() => {
    let grid_req = {
      message_type: "create_grid_request",
      rows: 5,
      cols: 5,
    };
    console.log(JSON.stringify(grid_req));
    send_when_ready(JSON.stringify(grid_req));
  });

  function getLetter(coord: Coordinate): string {
    return wordGrid[coord.row][coord.col].letter;
  }

  function confirmWordIfFound(word: string): boolean {
    return dict.confirmWordIfFound(word);
  }

  function confirmTiles(coordList: Coordinate[]) {
    for (let coord of coordList) {
      wordGrid[coord.row][coord.col].containedInFoundWord = true;
    }
  }

  function isConfirmed(coord: Coordinate): boolean {
    return wordGrid[coord.row][coord.col].containedInFoundWord;
  }

  return {
    rows,
    cols,
    getLetter,
    confirmWordIfFound,
    confirmTiles,
    isConfirmed,
  };
}

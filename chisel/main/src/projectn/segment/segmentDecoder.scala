package projectn.segment

import chisel3._
import chisel3.util._

class segmentDecoder extends Module {
  val io = IO(new Bundle {
    val b = Input(UInt(4.W))
    val h = Output(UInt(8.W))
  })

  io.h := "b00000000".U

  switch(io.b) {
    is("h0".U) { io.h := "b00000011".U } // 0
    is("h1".U) { io.h := "b10011111".U } // 1
    is("h2".U) { io.h := "b00100101".U } // 2
    is("h3".U) { io.h := "b00001101".U } // 3
    is("h4".U) { io.h := "b10011001".U } // 4
    is("h5".U) { io.h := "b01001001".U } // 5
    is("h6".U) { io.h := "b01000001".U } // 6
    is("h7".U) { io.h := "b00011111".U } // 7
    is("h8".U) { io.h := "b00000001".U } // 8
    is("h9".U) { io.h := "b00001001".U } // 9
    is("hA".U) { io.h := "b00010001".U } // A
    is("hB".U) { io.h := "b11000001".U } // b
    is("hC".U) { io.h := "b01100011".U } // C
    is("hD".U) { io.h := "b10000101".U } // d
    is("hE".U) { io.h := "b01100001".U } // E
    is("hF".U) { io.h := "b01110001".U } // F
  }
}

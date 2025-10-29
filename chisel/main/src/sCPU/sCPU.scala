package sCPU

import chisel3._
import chisel3.util._

class sCPU extends Module {
  val io = IO(new Bundle {
    val result = Output(UInt(8.W))
  })

  val pc = RegInit(0.U(3.W))
  val R  = RegInit(VecInit(Seq.fill(4)(0.U(8.W))))
  val M  = RegInit(
    VecInit(
      Seq(
        0x8a.U(8.W), // 0b10001010
        0x90.U(8.W), // 0b10010000
        0xa0.U(8.W), // 0b10100000
        0xb1.U(8.W), // 0b10110001
        0x17.U(8.W), // 0b00010111
        0x29.U(8.W), // 0b00101001
        0xd1.U(8.W), // 0b11010001
        0xdf.U(8.W)  // 0b11011111
      )
    )
  )

  val ins    = M(pc)
  val opcode = ins(7, 6)

  switch(opcode) {
    // li
    is("b10".U) {
      val rd  = ins(5, 4) // 目标寄存器索引
      val imm = ins(3, 0) // 立即数
      R(rd) := imm
      pc    := pc + 1.U
    }

    // add
    is("b00".U) {
      val rd  = ins(5, 4) // 目标寄存器
      val rs1 = ins(3, 2) // 源寄存器1
      val rs2 = ins(1, 0) // 源寄存器2
      R(rd) := R(rs1) + R(rs2)
      pc    := pc + 1.U
    }

    // bner0
    is("b11".U) {
      val rs     = ins(1, 0) // 源寄存器
      val target = ins(5, 2) // 跳转目标地址
      when(R(0) === R(rs)) {
        pc := pc + 1.U
      }.otherwise {
        pc := target
      }
    }
  }

  io.result := R(2)
}

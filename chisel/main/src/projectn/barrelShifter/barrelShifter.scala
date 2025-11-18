package projectn.barrelShifter

import chisel3._
import chisel3.util._

/*
核心思路:
分为 s 个阶段, s_2 s_1 s_0
 */

class barrelShifter_v1(
  WIDTH: Int = 8, // 位宽, 必须是2的整数幂
  SHIFT: Int = 3  // 移位位数, 等于 log_2(WIDTH)
) extends Module {
  // 参数判断
  require(
    SHIFT == log2Ceil(WIDTH),
    s"SHIFT must be equals to log2Ceil(WIDTH), got SHIFT=$SHIFT, log2Ceil(WIDTH)=${log2Ceil(WIDTH)}"
  )

  val io = IO(new Bundle {
    val QIn            = Input(UInt(WIDTH.W))
    val shiftAmount    = Input(UInt(SHIFT.W))
    val shiftDirection = Input(Bool()) // 1: 左; 0: 右
    val shiftOperation = Input(Bool()) // 1: 算术; 0: 逻辑
    val QOut           = Output(UInt(WIDTH.W))
  })

  val sign      = Mux(io.shiftOperation, io.QIn(WIDTH - 1), 0.B) // 符号位
  var stageData = io.QIn                                         // 阶段数据

  // 位移阶段
  for (i <- 0 until SHIFT) {
    val shiftStage   = io.shiftAmount(i) // 阶段数 S_i
    val shiftAmt     = 1 << i            // 该阶段移位位数 1, 2, 4
    val nextStageVec = Wire(Vec(WIDTH, UInt(1.W)))

    Seq.tabulate(WIDTH) { j =>
      val leftIndex  = j - shiftAmt
      val rightIndex = j + shiftAmt

      val leftBit  = if (leftIndex >= 0) stageData(leftIndex) else 0.B
      val rightBit = if (rightIndex < WIDTH) stageData(rightIndex) else sign

      val sel = Cat(io.shiftDirection, shiftStage)
      nextStageVec(j) := MuxLookup(sel, stageData(j))(
        Seq(
          "b11".U -> leftBit,      // 左移
          "b10".U -> stageData(j), // 左移未使能
          "b01".U -> rightBit,     // 右移
          "b00".U -> stageData(j)  // 右移未使能
        )
      )
    }
    val nextStage = nextStageVec.asUInt
    stageData = nextStage
  }
  io.QOut := stageData
}

// 第二版, 前面按位移位有点复杂了
class barrelShifter_v2(
  WIDTH: Int = 8, // 位宽, 必须是2的整数幂
  SHIFT: Int = 3  // 移位位数, 等于 log_2(WIDTH)
) extends Module {
  // 参数判断
  require(
    SHIFT == log2Ceil(WIDTH),
    s"SHIFT must be equals to log2Ceil(WIDTH), got SHIFT=$SHIFT, log2Ceil(WIDTH)=${log2Ceil(WIDTH)}"
  )

  val io = IO(new Bundle {
    val QIn            = Input(UInt(WIDTH.W))
    val shiftAmount    = Input(UInt(SHIFT.W))
    val shiftDirection = Input(Bool()) // 1: 左; 0: 右
    val shiftOperation = Input(Bool()) // 1: 算术; 0: 逻辑
    val QOut           = Output(UInt(WIDTH.W))
  })

  // 定义 SHIFT+1 列的向量, 每列记录每阶段的结果
  val stageData = Wire(Vec(SHIFT + 1, UInt(WIDTH.W)))
  stageData(0) := io.QIn

  val sign = Mux(io.shiftOperation, io.QIn(WIDTH - 1), 0.B).asUInt // 符号位

  // 位移阶段
  Seq.tabulate(SHIFT)(i => {
    val shiftAmt = 1 << i // 该阶段移位位数 1, 2, 4
    stageData(i + 1) := Mux(
      io.shiftAmount(i),
      Mux(
        io.shiftDirection,
        stageData(i) << shiftAmt,                                           // 左移
        (Cat(Fill(shiftAmt, sign), stageData(i)) >> shiftAmt)(WIDTH - 1, 0) // 右移
      ),
      stageData(i)
    )
  })
  io.QOut := stageData(SHIFT)
}

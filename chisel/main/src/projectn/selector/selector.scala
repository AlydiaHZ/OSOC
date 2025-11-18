package projectn.selector

import chisel3._
import chisel3.util.Cat

class MuxKeyInternal(
  NR_KEY:      Int = 2, // 键值对数量
  KEY_LEN:     Int = 1, // 键位宽
  DATA_LEN:    Int = 1, // 值位宽
  HAS_DEFAULT: Boolean = false)
    extends Module {
  val io = IO(new Bundle {
    val key         = Input(UInt(KEY_LEN.W))                         // 键
    val default_out = if (HAS_DEFAULT) Some(Input(UInt(DATA_LEN.W))) else None
    val lut         = Input(UInt((NR_KEY * (KEY_LEN + DATA_LEN)).W)) // 键值对
    val out         = Output(UInt(DATA_LEN.W))                       // 值
  })

  val PAIR_LEN = KEY_LEN + DATA_LEN

  // 分离数据
  val pairList = Wire(Vec(NR_KEY, UInt(PAIR_LEN.W)))
  val keyList  = Wire(Vec(NR_KEY, UInt(KEY_LEN.W)))
  val dataList = Wire(Vec(NR_KEY, UInt(DATA_LEN.W)))
  for (i <- 0 until NR_KEY) {
    pairList(i) := io.lut(PAIR_LEN * (i + 1) - 1, PAIR_LEN * i)
    dataList(i) := pairList(i)(DATA_LEN - 1, 0)
    keyList(i)  := pairList(i)(PAIR_LEN - 1, DATA_LEN)
  }

  // 查找匹配
  val hitVec = VecInit(keyList.map(_ === io.key))
  val hit    = hitVec.reduce(_ || _) // 键存在

  // 查找值
  val muxedData = VecInit(
    hitVec.zip(dataList).map { case (k, v) => Mux(k, v, 0.U) }
  ).reduce(_ | _)

  // 输出结果
  if (HAS_DEFAULT) {
    io.out := Mux(hit, muxedData, io.default_out.get)
  } else {
    io.out := muxedData
  }
}

class MuxKey(
  NR_KEY:   Int = 2, // 键值对数量
  KEY_LEN:  Int = 1, // 键位宽
  DATA_LEN: Int = 1) // 值位宽
    extends Module {
  val io = IO(new Bundle {
    val key = Input(UInt(KEY_LEN.W))                         // 键
    val lut = Input(UInt((NR_KEY * (KEY_LEN + DATA_LEN)).W)) // 键值对
    val out = Output(UInt(DATA_LEN.W))                       // 值
  })

  val muxInternal = Module(new MuxKeyInternal(NR_KEY, KEY_LEN, DATA_LEN, false))
  muxInternal.io.key := io.key
  muxInternal.io.lut := io.lut
  io.out             := muxInternal.io.out
}

class MuxKeyWithDefault(
  NR_KEY:   Int = 2, // 键值对数量
  KEY_LEN:  Int = 1, // 键位宽
  DATA_LEN: Int = 1) // 值位宽
    extends Module {
  val io = IO(new Bundle {
    val key         = Input(UInt(KEY_LEN.W))                         // 键
    val default_out = Input(UInt(DATA_LEN.W))                        // 默认值
    val lut         = Input(UInt((NR_KEY * (KEY_LEN + DATA_LEN)).W)) // 键值对
    val out         = Output(UInt(DATA_LEN.W))                       // 值
  })

  val muxInternal = Module(new MuxKeyInternal(NR_KEY, KEY_LEN, DATA_LEN, true))
  muxInternal.io.key             := io.key
  muxInternal.io.lut             := io.lut
  muxInternal.io.default_out.get := io.default_out
  io.out                         := muxInternal.io.out
}

class mux21e extends Module {
  val io = IO(new Bundle {
    val a = Input(UInt(1.W))
    val b = Input(UInt(1.W))
    val s = Input(UInt(1.W))
    val y = Output(UInt(1.W))
  })

  val lut = Wire(UInt(4.W))
  lut := Cat(1.U, io.b, 0.U, io.a)

  val mux = Module(new MuxKey(2, 1, 1))
  mux.io.key := io.s
  mux.io.lut := lut
  io.y       := mux.io.out
}

class mux41b extends Module {
  val io = IO(new Bundle {
    val a = Input(UInt(4.W))
    val s = Input(UInt(2.W))
    val y = Output(UInt(1.W))
  })

  val mux = Module(new MuxKey(4, 2, 1))

  val lut = Wire(UInt(12.W))
  lut := Cat(
    3.U(2.W),
    io.a(3),
    2.U(2.W),
    io.a(2),
    1.U(2.W),
    io.a(1),
    0.U(2.W),
    io.a(0)
  )

  mux.io.key := io.s
  mux.io.lut := lut
  io.y       := mux.io.out
}
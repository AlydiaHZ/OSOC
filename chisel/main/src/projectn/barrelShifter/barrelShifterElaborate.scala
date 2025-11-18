package projectn.barrelShifter

object barrelShifterElaborate extends App {
  val firtoolOptions = Array(
    "--lowering-options=" + List(
      "disallowLocalVariables",
      "disallowPackedArrays",
      "locationInfoStyle=wrapInAtSquareBracket"
    ).reduce(_ + "," + _),
    "--disable-all-randomization",
    "--split-verilog",
    "-o",
    "../npc/vsrc/barrelShifter",
    "--strip-debug-info",
    "-lower-memories"
  )
  circt.stage.ChiselStage.emitSystemVerilogFile(new barrelShifter_v1(), args, firtoolOptions)
  circt.stage.ChiselStage.emitSystemVerilogFile(new barrelShifter_v2(), args, firtoolOptions)
}

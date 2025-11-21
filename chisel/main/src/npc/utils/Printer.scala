package npc.utils

object Printer {
  var enable = config.CONFIG_DEBUG
  def apply(p: chisel3.Printable): Unit =
    if (enable) chisel3.printf(p)
}

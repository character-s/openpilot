"""GS450h 警-6: 黄色 (warningSoft) から赤 (warningImmediateSystem) に進んだ時の音量の上限。

黄色と赤は同じ critical.wav で、上流は赤になった瞬間から 4 秒かけて最大音量まで上げる。車内が静かだと赤の 1.5 秒で
黄色の 3〜4 倍になる (12-26 の 1c5 seg25 で 0.18 -> 0.51、1c7 seg30 で 0.12 -> 0.47)。user「くそうるさい」。
黄色で一度知らせた後なので、黄色の ESCALATION_GAIN 倍で止める。

いきなり赤で出る警告、よそ見の警告 (warningImmediateUser)、selfdrived が固まった時の警告は上流のまま最大まで上げる。
"""
ESCALATION_GAIN = 1.5  # +3.5 dB


def ramp_ceiling(escalated: bool, current_volume: float, max_volume: float) -> float:
  return min(max_volume, current_volume * ESCALATION_GAIN) if escalated else max_volume

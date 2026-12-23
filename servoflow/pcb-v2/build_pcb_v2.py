# ServoFlow klon v2: tvar ako originál SABIK-NEMBUS-SF / Pluggit ASP-SF.
# Úzky modul, ktorý sa ZASUNIE PRIAMO na J14 (40a) a J34 (40b) na doske rekuperácie
# (zásuvky zospodu). Snímač 1 je na jednom konci (za J14), snímač 2 na druhom (za J34).
# Súradnice sú pri pohľade zhora na dosku rekuperácie, rovnako ako na fotke:
#   J14 pin 1 = (0, 0), piny idú nadol po 2,5 mm a J34 leží pod J14.
#   Relé je VĽAVO od konektorov, preto doska siaha doľava len 2 mm.
# Spustenie: "C:\Program Files\KiCad\10.0\bin\python.exe" build_pcb_v2.py
#
# !!! PRED VÝROBOU ODMERAŤ (odhad z fotky, presnosť asi ±1 mm):
J34_DY = 30.5   # vzdialenosť J14 pin 1 a J34 pin 1 pozdĺž radu pinov [mm]
J34_DX = 1.5    # bočný posun radu pinov J34 voči J14, + = smerom od relé [mm]
import os
import pcbnew as p

PITCH = 2.5
HERE = os.path.dirname(os.path.abspath(__file__))
KLIB = r"C:\Program Files\KiCad\10.0\share\kicad\footprints"
OUT = os.path.join(HERE, "v2", "servoflow-klon-v2.kicad_pcb")
LIB = os.path.join(HERE, "servoflow.pretty")
os.makedirs(os.path.dirname(OUT), exist_ok=True)

mm = p.FromMM
def V(x, y): return p.VECTOR2I(mm(x), mm(y))

SX = 7.0
S1 = (SX, -19.0)
S2Y = J34_DY + 2 * PITCH + 19.0
S2 = (SX, S2Y)
X0, X1 = -2.5, 16.5
Y0, Y1 = S1[1] - 16.5, S2Y + 16.5

board = p.BOARD()
board.GetDesignSettings().SetBoardThickness(mm(1.6))
NETS = {}
for n in ["GND", "VCC", "SCL1", "SDA1", "SCL2", "SDA2", "DETECT"]:
    ni = p.NETINFO_ITEM(board, n); board.Add(ni); NETS[n] = ni

def seg(parent, layer, a, b, w):
    s = p.PCB_SHAPE(parent); s.SetShape(p.SHAPE_T_SEGMENT)
    s.SetStart(V(*a)); s.SetEnd(V(*b)); s.SetLayer(layer); s.SetWidth(mm(w))
    parent.Add(s)

C = 0.8
pts = [(X0 + C, Y0), (X1 - C, Y0), (X1, Y0 + C), (X1, Y1 - C), (X1 - C, Y1), (X0 + C, Y1),
       (X0, Y1 - C), (X0, Y0 + C), (X0 + C, Y0)]
for a, b in zip(pts, pts[1:]):
    seg(board, p.Edge_Cuts, a, b, 0.1)

def make_socket(n):
    """Zásuvka 1xN s roztečou 2,50 mm, osadená ZOSPODU (na kolíky XH na doske rekuperácie)."""
    fp = p.FOOTPRINT(board)
    fp.SetFPID(p.LIB_ID("servoflow", f"Socket_1x{n:02d}_P2.50mm_Bottom"))
    for i in range(n):
        pd = p.PAD(fp); pd.SetNumber(str(i + 1)); pd.SetAttribute(p.PAD_ATTRIB_PTH)
        pd.SetShape(p.F_Cu, p.PAD_SHAPE_RECTANGLE if i == 0 else p.PAD_SHAPE_CIRCLE)
        pd.SetSize(p.F_Cu, V(1.7, 1.7)); pd.SetDrillSize(V(1.0, 1.0))
        pd.SetLayerSet(p.PAD.PTHMask()); pd.SetPosition(V(0, i * PITCH)); fp.Add(pd)
    y0, y1 = -1.27, (n - 1) * PITCH + 1.27
    for layer, w, m in [(p.B_SilkS, 0.15, 0.0), (p.B_CrtYd, 0.05, 0.3)]:
        r = [(-1.27 - m, y0 - m), (1.27 + m, y0 - m), (1.27 + m, y1 + m), (-1.27 - m, y1 + m), (-1.27 - m, y0 - m)]
        for a, b in zip(r, r[1:]):
            seg(fp, layer, a, b, w)
    fp.Reference().SetLayer(p.B_SilkS); fp.Reference().SetVisible(False)
    fp.Value().SetLayer(p.F_Fab)
    return fp

io = p.PCB_IO_MGR.FindPlugin(p.PCB_IO_MGR.KICAD_SEXP)
for n in (3, 4):
    io.FootprintSave(LIB, make_socket(n))

def place(lib, name, ref, value, pos, rot=0, back=False):
    fp = p.FootprintLoad(lib, name)
    fp.SetReference(ref); fp.SetValue(value); fp.SetPosition(V(*pos))
    if rot: fp.SetOrientationDegrees(rot)
    board.Add(fp)
    if back: fp.Flip(V(*pos), p.FLIP_DIRECTION_LEFT_RIGHT)
    return fp

def pads(fp):
    return {pd.GetNumber(): (p.ToMM(pd.GetPosition().x), p.ToMM(pd.GetPosition().y)) for pd in fp.Pads() if pd.GetNumber()}

def setnets(fp, m):
    for pd in fp.Pads():
        if pd.GetNumber() in m: pd.SetNet(NETS[m[pd.GetNumber()]])

# S1: piny vľavo (x = SX-2,75), pin 4 (SDA) najbližšie ku konektorom
s1 = place(LIB, "Sensirion_SDP81x_Tube", "S1", "SDP810-125Pa", S1, rot=-90)
# S2: piny vpravo (x = SX+2,75), pin 4 (SDA) najbližšie ku konektorom
s2 = place(LIB, "Sensirion_SDP81x_Tube", "S2", "SDP810-125Pa", S2, rot=90)
setnets(s1, {"1": "SCL1", "2": "VCC", "3": "GND", "4": "SDA1"})
setnets(s2, {"1": "SCL2", "2": "VCC", "3": "GND", "4": "SDA2"})
j1 = place(LIB, "Socket_1x04_P2.50mm_Bottom", "J1", "na J14 (40a)", (0, 0))
j2 = place(LIB, "Socket_1x03_P2.50mm_Bottom", "J2", "na J34 (40b)", (J34_DX, J34_DY))
setnets(j1, {"1": "SCL1", "2": "SDA1", "3": "SCL2", "4": "SDA2"})
setnets(j2, {"1": "VCC", "2": "DETECT", "3": "GND"})
P1, P2, PJ1, PJ2 = pads(s1), pads(s2), pads(j1), pads(j2)

CAP = "C_0805_2012Metric_Pad1.18x1.45mm_HandSolder"
RES = "R_0805_2012Metric_Pad1.20x1.40mm_HandSolder"
def two_pin(lib, name, ref, val, pos, back, net_low_y, net_high_y):
    fp = place(os.path.join(KLIB, lib), name, ref, val, pos, rot=90, back=back)
    pp = pads(fp); lo = min(pp, key=lambda k: pp[k][1]); hi = "2" if lo == "1" else "1"
    setnets(fp, {lo: net_low_y, hi: net_high_y}); fp.Reference().SetVisible(False)
    return fp, pp[lo], pp[hi]

# C1 zospodu medzi VDD (y -20) a GND (y -18) snímača S1
c1, c1v, c1g = two_pin("Capacitor_SMD.pretty", CAP, "C1", "100n", (P1["2"][0] + 2.25, -19.0), True, "VCC", "GND")
# C2 zospodu vpravo od S2, VCC je nižšie (y väčšie), GND vyššie
c2, c2g, c2v = two_pin("Capacitor_SMD.pretty", CAP, "C2", "100n", (P2["2"][0] + 2.25, S2Y), True, "GND", "VCC")
# R1 hore medzi J34.1 (VCC) a J34.2 (DETECT)
r1, r1v, r1d = two_pin("Resistor_SMD.pretty", RES, "R1", "1k", (J34_DX + 3.0, J34_DY + PITCH / 2), False, "VCC", "DETECT")

def track(pts, net, layer=p.F_Cu, w=0.25):
    for a, b in zip(pts, pts[1:]):
        t = p.PCB_TRACK(board); t.SetStart(V(*a)); t.SetEnd(V(*b))
        t.SetLayer(layer); t.SetWidth(mm(w)); t.SetNet(NETS[net]); board.Add(t)

def via(x, y, net="GND"):
    v = p.PCB_VIA(board); v.SetPosition(V(x, y)); v.SetDrill(mm(0.4)); v.SetWidth(mm(0.8))
    v.SetNet(NETS[net]); board.Add(v)

xs1 = P1["1"][0]          # 4.25
xs2 = P2["1"][0]          # 9.75
# --- vrch: I2C ---
track([P1["1"], (xs1 - 1.5, P1["1"][1]), (xs1 - 1.5, -3.0), (0.0, -3.0), PJ1["1"]], "SCL1")
track([P1["4"], (xs1, -1.5), (2.25, 0.5), (2.25, 1.5), (1.25, 2.5), PJ1["2"]], "SDA1")
track([P2["4"], (xs2, 9.5), (2.0, 9.5), PJ1["4"]], "SDA2")
track([P2["1"], (xs2 + 1.5, P2["1"][1]), (xs2 + 1.5, 5.0), PJ1["3"]], "SCL2")
# --- vrch: DETECT a VCC k R1 ---
track([PJ2["1"], (r1v[0], PJ2["1"][1]), r1v], "VCC", p.F_Cu, 0.4)
track([PJ2["2"], (r1d[0], PJ2["2"][1]), r1d], "DETECT")
# --- spodok: napájanie ---
XV = 8.9
track([PJ2["1"], (XV, PJ2["1"][1]), (XV, P1["2"][1]), P1["2"]], "VCC", p.B_Cu, 0.4)
track([(XV, PJ2["1"][1]), (XV, S2Y - 7.5), (XV - 0.35, S2Y - 7.15), (XV - 0.35, P2["2"][1]), P2["2"]], "VCC", p.B_Cu, 0.4)
track([P2["2"], (c2v[0], P2["2"][1]), c2v], "VCC", p.B_Cu, 0.4)
# GND snímačov priamo na GND kondenzátora (kratšia slučka)
track([P1["3"], (c1g[0], P1["3"][1]), c1g], "GND", p.B_Cu, 0.4)
track([P2["3"], (c2g[0], P2["3"][1]), c2g], "GND", p.B_Cu, 0.4)

for layer in (p.F_Cu, p.B_Cu):
    z = p.ZONE(board); z.SetLayer(layer); z.SetNet(NETS["GND"])
    z.SetLocalClearance(mm(0.3)); z.SetMinThickness(mm(0.25))
    z.SetPadConnection(p.ZONE_CONNECTION_THERMAL)
    ol = z.Outline(); ol.NewOutline()
    for (x, y) in [(X0, Y0), (X1, Y0), (X1, Y1), (X0, Y1)]:
        ol.Append(mm(x), mm(y))
    board.Add(z)
for (x, y) in [(0.3, -12.0), (14.5, -28.0), (14.5, -14.0), (14.5, 0.0), (14.5, 15.0), (14.5, 30.0),
               (6.0, 16.0), (6.0, 24.0), (14.5, 46.0), (14.5, 60.0), (5.0, 60.0), (0.3, 50.0), (0.3, 40.0), (13.0, 51.0)]:
    via(x, y)

def text(s, x, y, size=1.0, layer=p.F_SilkS, rot=0):
    t = p.PCB_TEXT(board); t.SetText(s); t.SetPosition(V(x, y)); t.SetLayer(layer)
    t.SetTextSize(V(size, size)); t.SetTextThickness(mm(size * 0.15))
    if rot: t.SetTextAngleDegrees(rot)
    if layer == p.B_SilkS: t.SetMirrored(True)
    board.Add(t)

text("1", 13.5, -3.0, 1.5)
text("2", 13.5, S2Y - 16.0, 1.5)
text("J14", 0.0, -1.9, 0.8)
text("J34", J34_DX, J34_DY - 1.9, 0.8)
text("ServoFlow klon v2", 12.2, J34_DY / 2 + 2.0, 0.9, rot=90)

p.ZONE_FILLER(board).Fill(board.Zones())
board.Save(OUT)
print("ulozene:", OUT, "rozmer", X1 - X0, "x", round(Y1 - Y0, 2))
print("S1", P1, "\nS2", P2, "\nJ1", PJ1, "\nJ2", PJ2, "\nC1", c1v, c1g, "C2", c2v, c2g, "R1", r1v, r1d)

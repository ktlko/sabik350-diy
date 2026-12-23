# Generator dosky klonu ServoFlow (2x Sensirion SDP810-125Pa) pre KiCad 10 (pcbnew python).
# Spustit: "C:\Program Files\KiCad\10.0\bin\python.exe" build_pcb.py
# Vystup: servoflow-klon.kicad_pcb + kniznica servoflow.pretty (patica SDP810)
import os
import pcbnew as p

HERE = os.path.dirname(os.path.abspath(__file__))
KLIB = r"C:\Program Files\KiCad\10.0\share\kicad\footprints"
OUT = os.path.join(HERE, "servoflow-klon.kicad_pcb")
LIB = os.path.join(HERE, "servoflow.pretty")

mm = p.FromMM
def V(x, y): return p.VECTOR2I(mm(x), mm(y))

W, H = 80.0, 42.0                     # rozmer dosky
S1 = (22.0, 17.0)                     # stred snimaca 1 (privod)
S2 = (58.0, 17.0)                     # stred snimaca 2 (odvod)
PIN_Y = 2.75                          # rad pinov snimaca od stredu (datasheet obr. 3)
J1_P1 = (30.0, 36.0)                  # XH 4P -> J14
J2_P1 = (44.0, 36.0)                  # XH 3P -> J34

board = p.BOARD()
ds = board.GetDesignSettings()
ds.SetBoardThickness(mm(1.6))
ds.m_TrackMinWidth = mm(0.2)
ds.m_MinClearance = mm(0.2)

# ---------------- siete ----------------
NETS = {}
for n in ["GND", "VCC", "SCL1", "SDA1", "SCL2", "SDA2", "DETECT"]:
    ni = p.NETINFO_ITEM(board, n)
    board.Add(ni)
    NETS[n] = ni

# ---------------- obrys ----------------
def edge(x1, y1, x2, y2):
    s = p.PCB_SHAPE(board)
    s.SetShape(p.SHAPE_T_SEGMENT)
    s.SetStart(V(x1, y1)); s.SetEnd(V(x2, y2))
    s.SetLayer(p.Edge_Cuts); s.SetWidth(mm(0.1))
    board.Add(s)
for a in [(0, 0, W, 0), (W, 0, W, H), (W, H, 0, H), (0, H, 0, 0)]:
    edge(*a)

# ---------------- patica SDP810 ----------------
def pad_set(pad, shape, size, drill=None, attr=p.PAD_ATTRIB_PTH):
    pad.SetAttribute(attr)
    try:
        pad.SetShape(p.F_Cu, shape); pad.SetSize(p.F_Cu, size)
    except TypeError:
        pad.SetShape(shape); pad.SetSize(size)
    if drill is not None:
        pad.SetDrillSize(drill)
    if attr == p.PAD_ATTRIB_NPTH:
        pad.SetLayerSet(p.PAD.UnplatedHoleMask())
    else:
        pad.SetLayerSet(p.PAD.PTHMask())

def make_sdp810():
    fp = p.FOOTPRINT(board)
    fp.SetFPID(p.LIB_ID("servoflow", "Sensirion_SDP81x_Tube"))
    fp.SetReference("S?"); fp.SetValue("SDP810-125Pa")
    # signalove piny: 1 SCL, 2 VDD, 3 GND, 4 SDA (rozostup 2 mm), datasheet SDP8xx v1.1 obr. 3
    for i, x in enumerate([-3.0, -1.0, 1.0, 3.0]):
        pd = p.PAD(fp)
        pd.SetNumber(str(i + 1))
        pad_set(pd, p.PAD_SHAPE_RECTANGLE if i == 0 else p.PAD_SHAPE_CIRCLE,
                V(1.5, 1.5), V(0.9, 0.9))
        pd.SetPosition(V(x, PIN_Y))
        fp.Add(pd)
    # otvory pre zacvakavacie nozicky / skrutky (NPTH), s rezervou
    holes = [(-11.1, -4.45, 2.2), (-11.1, 5.95, 2.2), (11.1, -5.95, 2.2), (11.1, 5.95, 2.2),
             (-12.0, 0.0, 2.7), (12.0, 0.0, 2.7), (-11.3, 3.0, 1.0), (11.3, -3.0, 1.0)]
    for (x, y, d) in holes:
        pd = p.PAD(fp)
        pd.SetNumber("")
        pad_set(pd, p.PAD_SHAPE_CIRCLE, V(d, d), V(d, d), p.PAD_ATTRIB_NPTH)
        pd.SetPosition(V(x, y))
        fp.Add(pd)
    # obrys puzdra 29 x 18 na potlaci a courtyard
    for layer, w, hw, hh in [(p.F_SilkS, 0.15, 14.5, 9.0), (p.F_CrtYd, 0.05, 15.0, 9.5)]:
        pts = [(-hw, -hh), (hw, -hh), (hw, hh), (-hw, hh), (-hw, -hh)]
        for a, b in zip(pts, pts[1:]):
            s = p.PCB_SHAPE(fp)
            s.SetShape(p.SHAPE_T_SEGMENT)
            s.SetStart(V(*a)); s.SetEnd(V(*b))
            s.SetLayer(layer); s.SetWidth(mm(w))
            fp.Add(s)
    # znacka pinu 1
    s = p.PCB_SHAPE(fp)
    s.SetShape(p.SHAPE_T_CIRCLE)
    s.SetCenter(V(-3.0, PIN_Y + 1.6)); s.SetEnd(V(-2.75, PIN_Y + 1.6))
    s.SetLayer(p.F_SilkS); s.SetWidth(mm(0.5)); s.SetFilled(True)
    fp.Add(s)
    fp.Reference().SetPosition(V(0, -7.5)); fp.Reference().SetLayer(p.F_SilkS)
    fp.Value().SetPosition(V(0, -5.5)); fp.Value().SetLayer(p.F_Fab)
    return fp

os.makedirs(LIB, exist_ok=True)
tmpl = make_sdp810()
p.PCB_IO_MGR.FindPlugin(p.PCB_IO_MGR.KICAD_SEXP).FootprintSave(LIB, tmpl)

def place_lib(lib, name, ref, value, pos, rot=0):
    fp = p.FootprintLoad(lib, name)
    fp.SetReference(ref); fp.SetValue(value)
    fp.SetPosition(V(*pos))
    if rot: fp.SetOrientationDegrees(rot)
    board.Add(fp)
    return fp

def setnets(fp, mapping):
    for pd in fp.Pads():
        n = pd.GetNumber()
        if n in mapping:
            pd.SetNet(NETS[mapping[n]])

s1 = place_lib(LIB, "Sensirion_SDP81x_Tube", "S1", "SDP810-125Pa", S1)
s2 = place_lib(LIB, "Sensirion_SDP81x_Tube", "S2", "SDP810-125Pa", S2)
setnets(s1, {"1": "SCL1", "2": "VCC", "3": "GND", "4": "SDA1"})
setnets(s2, {"1": "SCL2", "2": "VCC", "3": "GND", "4": "SDA2"})

j1 = place_lib(os.path.join(KLIB, "Connector_JST.pretty"), "JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical",
               "J1", "J14 (XH 4P)", J1_P1)
setnets(j1, {"1": "SCL1", "2": "SDA1", "3": "SCL2", "4": "SDA2"})
j2 = place_lib(os.path.join(KLIB, "Connector_JST.pretty"), "JST_XH_B3B-XH-A_1x03_P2.50mm_Vertical",
               "J2", "J34 (XH 3P)", J2_P1)
setnets(j2, {"1": "VCC", "2": "DETECT", "3": "GND"})
for _j in (j1, j2):
    _j.Reference().SetVisible(False)   # popis je v texte "J1 -> J14" / "J2 -> J34"

c1 = place_lib(os.path.join(KLIB, "Capacitor_SMD.pretty"), "C_0805_2012Metric_Pad1.18x1.45mm_HandSolder",
               "C1", "100n", (22.0, 29.5))
c2 = place_lib(os.path.join(KLIB, "Capacitor_SMD.pretty"), "C_0805_2012Metric_Pad1.18x1.45mm_HandSolder",
               "C2", "100n", (58.0, 29.5))
setnets(c1, {"1": "VCC", "2": "GND"}); setnets(c2, {"1": "VCC", "2": "GND"})
r1 = place_lib(os.path.join(KLIB, "Resistor_SMD.pretty"), "R_0805_2012Metric_Pad1.20x1.40mm_HandSolder",
               "R1", "1k", (46.5, 30.0), rot=-90)
setnets(r1, {"1": "VCC", "2": "DETECT"})

for i, (x, y) in enumerate([(3.5, 3.5), (W - 3.5, 3.5), (3.5, H - 3.5), (W - 3.5, H - 3.5)]):
    place_lib(os.path.join(KLIB, "MountingHole.pretty"), "MountingHole_3.2mm_M3", f"H{i+1}", "M3", (x, y))

def padpos(fp, num):
    for pd in fp.Pads():
        if pd.GetNumber() == num:
            q = pd.GetPosition(); return (p.ToMM(q.x), p.ToMM(q.y))
    raise KeyError(num)

# ---------------- cesty ----------------
def track(pts, net, layer=p.F_Cu, w=0.4):
    for a, b in zip(pts, pts[1:]):
        t = p.PCB_TRACK(board)
        t.SetStart(V(*a)); t.SetEnd(V(*b))
        t.SetLayer(layer); t.SetWidth(mm(w)); t.SetNet(NETS[net])
        board.Add(t)

def via(x, y, net):
    v = p.PCB_VIA(board)
    v.SetPosition(V(x, y)); v.SetDrill(mm(0.4)); v.SetWidth(mm(0.8))
    v.SetNet(NETS[net]); board.Add(v)

s1_scl, s1_vdd, s1_sda = padpos(s1, "1"), padpos(s1, "2"), padpos(s1, "4")
s2_scl, s2_vdd, s2_sda = padpos(s2, "1"), padpos(s2, "2"), padpos(s2, "4")
j1p = [padpos(j1, str(i)) for i in range(1, 5)]
j2p = [padpos(j2, str(i)) for i in range(1, 4)]
c1v, c2v = padpos(c1, "1"), padpos(c2, "1")
r1v, r1d = padpos(r1, "1"), padpos(r1, "2")
TRUNK = 27.5

# VCC (vrch): kmen y=27.5 medzi snimacmi, odbocky na VDD, C1, C2, J2.1, R1
track([s1_vdd, (s1_vdd[0], TRUNK), (s2_vdd[0], TRUNK), s2_vdd], "VCC")
track([(c1v[0], TRUNK), c1v], "VCC")
track([(c2v[0], TRUNK), c2v], "VCC")
track([(j2p[0][0], TRUNK), j2p[0]], "VCC")
track([(j2p[0][0], r1v[1]), r1v], "VCC")
# DETECT (vrch): R1.2 -> J2.2
track([r1d, (j2p[1][0], r1d[1]), j2p[1]], "DETECT")
# SCL1 (vrch)
track([s1_scl, (s1_scl[0], 32.0), (j1p[0][0], 32.0), j1p[0]], "SCL1", w=0.3)
# SDA1 (spodok)
track([s1_sda, (s1_sda[0], 33.5), (j1p[1][0], 33.5), j1p[1]], "SDA1", p.B_Cu, 0.3)
# SCL2 (spodok)
track([s2_scl, (s2_scl[0], 31.0), (j1p[2][0], 31.0), j1p[2]], "SCL2", p.B_Cu, 0.3)
# SDA2 (spodok, okolo J2 dole)
track([s2_sda, (s2_sda[0], 40.0), (j1p[3][0], 40.0), j1p[3]], "SDA2", p.B_Cu, 0.3)

# ---------------- GND plochy na oboch vrstvach ----------------
for layer in (p.F_Cu, p.B_Cu):
    z = p.ZONE(board)
    z.SetLayer(layer); z.SetNet(NETS["GND"])
    z.SetLocalClearance(mm(0.3))
    z.SetMinThickness(mm(0.25))
    z.SetPadConnection(p.ZONE_CONNECTION_THERMAL)
    ol = z.Outline(); ol.NewOutline()
    for (x, y) in [(0.5, 0.5), (W - 0.5, 0.5), (W - 0.5, H - 0.5), (0.5, H - 0.5)]:
        ol.Append(mm(x), mm(y))
    board.Add(z)

# prepojovacie GND prechodky (mimo ciest a otvorov)
for (x, y) in [(10, 30.5), (40, 4), (40, 24), (70, 30.5), (14, 38.5), (66, 38.5), (52, 26)]:
    via(x, y, "GND")

# ---------------- popisy ----------------
def text(s, x, y, size=1.2, layer=p.F_SilkS):
    t = p.PCB_TEXT(board)
    t.SetText(s); t.SetPosition(V(x, y)); t.SetLayer(layer)
    t.SetTextSize(V(size, size)); t.SetTextThickness(mm(size * 0.15))
    board.Add(t)

text("S1 PRIVOD -> J14 pin 1-2", S1[0], 6.0, 1.0)
text("S2 ODVOD -> J14 pin 3-4", S2[0], 6.0, 1.0)
text("J1 -> J14", 33.75, 40.5, 1.0)
text("J2 -> J34", 46.5, 40.5, 1.0)
text("ServoFlow klon v1", 40.0, 2.0, 1.0)

p.ZONE_FILLER(board).Fill(board.Zones())
board.Save(OUT)
print("ulozene:", OUT)

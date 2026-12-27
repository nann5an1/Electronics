import math, time, serial, pygame

PORT = "COM7"        # change to your Arduino's port
    SIGN = -1            # change to 1 if the plank tilts the wrong way

ser = serial.Serial(PORT, 115200, timeout=0.1)
time.sleep(2)        # the Uno restarts when the port opens

pygame.init()
screen = pygame.display.set_mode((800, 500))
clock = pygame.time.Clock()

CENTER = (400, 300)
HALF = 300           # half the plank length
angle = 0.0          # plank tilt in degrees
pos, vel = 0.0, 0.0  # ball position along the plank, and its speed

while True:
    for e in pygame.event.get():
        if e.type == pygame.QUIT:
            raise SystemExit

    # read all waiting lines and keep the newest
    line = None
    while ser.in_waiting:
        line = ser.readline().decode(errors="ignore").strip()
    if line:
        parts = line.split(",")
        if len(parts) == 3:
            try:
                ax, ay, az = map(float, parts)
                # atan2 turns two numbers into an angle: how far gravity swung from straight down
                angle = SIGN * math.degrees(math.atan2(ax, az))
            except ValueError:
                pass

    # ball physics: gravity pulls it along the tilted plank
    t = math.radians(angle)
    vel += math.sin(t) * 0.6
    vel *= 0.985                       # a little friction
    pos += vel
    if abs(pos) > HALF - 15:           # stop at the plank's ends
        pos = max(-HALF + 15, min(HALF - 15, pos))
        vel = -vel * 0.3

    # drawing
    d = (math.cos(t), math.sin(t))     # along the plank
    n = (math.sin(t), -math.cos(t))    # up from the plank
    p1 = (CENTER[0] - HALF * d[0], CENTER[1] - HALF * d[1])
    p2 = (CENTER[0] + HALF * d[0], CENTER[1] + HALF * d[1])
    ball = (CENTER[0] + pos * d[0] + 22 * n[0],
            CENTER[1] + pos * d[1] + 22 * n[1])

    screen.fill((20, 20, 30))
    pygame.draw.line(screen, (200, 200, 210), p1, p2, 12)
    pygame.draw.circle(screen, (240, 90, 60), (int(ball[0]), int(ball[1])), 15)
    pygame.display.flip()
    clock.tick(60)
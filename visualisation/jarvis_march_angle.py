import csv
import math

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Arc


# ============= #
# Configuration #
# ============= #
CSV_FILE_NAME = "../steps/jarvis_march_angle_steps.csv"

with open(CSV_FILE_NAME, mode='r', newline="") as file:
	reader = csv.DictReader(file)
	frames = list(reader)


# =========== #
# Chart Setup #
# =========== #
MIN_XY = -100.0
MAX_XY = 100.0
PADDING_XY = 10

plt.style.use("dark_background")
fig, ax = plt.subplots(figsize=(10, 10), layout="constrained")

ax.set_title("Jarvis March Convex Hull (Smallest Angle)", fontname="monospace", fontsize=20)
ax.set_xlabel("x", fontname="monospace", fontsize=16)
ax.set_ylabel("y", fontname="monospace", fontsize=16)

ax.set_xlim(MIN_XY - PADDING_XY, MAX_XY + PADDING_XY)
ax.set_ylim(MIN_XY - PADDING_XY, MAX_XY + PADDING_XY)

ax.grid(True, linestyle="--", alpha=0.6)


# ======= #
# Artists #
# ======= #
PASTEL_INDIGO = "#91a9ff"
PASTEL_PINK = "#ed80b3"
PASTEL_PURPLE = "#e099ff"
PASTEL_TEAL = "#80e9ed"

# Input points
input_points = ax.scatter(
    [], [], 
    color="lightgrey", 
    s=60
)
input_state = []

# Candidate point
candidate_point, = ax.plot(
    [], [],
    marker='o',
    markersize=11,
    linestyle="--",
    color=PASTEL_TEAL,    
    label="Candidate Point",
    zorder=4
)
candidate_state = [[], []]

# Selected point
selected_point, = ax.plot(
    [], [],
    marker='o',
    markersize=11,
    color=PASTEL_INDIGO,    
    label="Selected Point",
    zorder=5
)
selected_state = [[], []]

# Confirmed points
hull_points, = ax.plot(
    [], [],
    marker='o',
    markersize=9,
    color=PASTEL_PURPLE,
    label="Hull Points",
    linewidth=3,
    zorder=3
)
hull_state = [[], []]

extension_points, = ax.plot(
    [], [],
    color=PASTEL_PURPLE,
    linestyle=':',
    zorder=3
)
extension_state = [[], []]

final_hull_points, = ax.plot(
    [], [],
    marker='o',
    markersize=15,
    color=PASTEL_PINK,
    label="Hull Points",
    linewidth=5,
    zorder=7
)
final_hull_state = [[], []]

# Status text
status_text = ax.text(
    0.03,
    0.97,
    "",
    transform=ax.transAxes,
    fontsize=12,
    fontname="monospace",
    verticalalignment="top",
    bbox=dict(
        boxstyle="round,pad=0.4", facecolor="#15131c", edgecolor="black", alpha=0.8
    ),
)

angle_text = ax.text(
    0.75,
    0.97,
    "",
    transform=ax.transAxes,
    fontsize=12,
    fontname="monospace",
    verticalalignment="top",
    bbox=dict(
        boxstyle="round,pad=0.4", facecolor="#15131c", edgecolor="black", alpha=0.8
    ),
)

# Angle arcs
ARC_RADIUS = 10

candidate_arc = Arc(
    (0, 0), 
    width=ARC_RADIUS*2, 
    height=ARC_RADIUS*2,
    theta1=0, 
    theta2=0, 
    color=PASTEL_TEAL, 
    linewidth=1.5
)

selected_arc = Arc(
    (0, 0), 
    width=ARC_RADIUS*2, 
    height=ARC_RADIUS*2,
    theta1=0, 
    theta2=0, 
    color=PASTEL_INDIGO, 
    linewidth=1.5
)

ax.add_patch(candidate_arc)
ax.add_patch(selected_arc)


# ====== #
# Update #
# ====== #
def set_point(state, point, plot):
    state[0] = [point[0]]
    state[1] = [point[1]]
    plot.set_data(state)


def add_point(state, point, plot):
    state[0].append(point[0])
    state[1].append(point[1])
    plot.set_data(state)


def update_arc(arc, point, value):
    current = [hull_state[0][-1], hull_state[1][-1]]
    previous = [current[0] - 1, current[1]]

    if len(hull_state[0]) > 1:
        previous = [hull_state[0][-2], hull_state[1][-2]]

    v1 = (previous[0] - current[0], previous[1] - current[1])

    theta1 = (math.degrees(math.atan2(v1[1], v1[0])) + 180) % 360
    difference = math.degrees(value)

    arc.set_center(current)
    arc.theta1 = theta1
    arc.theta2 = theta1 + difference
    arc.set_visible(True)


EXTENSION_LENGTH = 15
def extend_line(a, b, length=EXTENSION_LENGTH):
    dx = b[0] - a[0]
    dy = b[1] - a[1]

    magnitude = math.hypot(dx, dy)

    dx /= magnitude
    dy /= magnitude

    return [
        b[0] + dx * length,
        b[1] + dy * length
    ]


min_angle = 2 * math.pi
def update(frame_index):
    global input_state, current_state, candidate_state, extension_state, final_hull_state, min_angle, selected_state, hull_state

    row, event, point, value = None, None, None, None
    if frame_index == len(frames):
        add_point(final_hull_state, [final_hull_state[0][0], final_hull_state[1][0]], final_hull_points)

    else:
        # Get row data
        row = frames[frame_index]
    
        event = row["event"]
        point = [float(row["x"]), float(row["y"])]
        value = float(row["value"]) if row["value"] else None

        status_text.set_text(
            f"Event: {event}\nPoint: ({point[0]}, {point[1]})"
        )

    candidate_arc.set_visible(False)
    selected_arc.set_visible(False)
    
    # Process event
    if event == "INPUT":
        input_state.append(point)
        input_points.set_offsets(input_state)

    elif event == "CONFIRMED":
        min_angle = 2 * math.pi
        angle_text.set_visible(False)
        add_point(hull_state, point, hull_points)

        set_point(extension_state, point, extension_points)
        next_point = [point[0] + EXTENSION_LENGTH, point[1]]
        if len(hull_state[0]) > 1:
            prev_point = [hull_state[0][-2], hull_state[1][-2]]
            next_point = extend_line(prev_point, point)
        add_point(extension_state, next_point, extension_points)

        set_point(candidate_state, point, candidate_point)
        set_point(selected_state, point, selected_point)

    elif event == "CONSIDERING":
        if len(candidate_state[0]) == 1:
            add_point(candidate_state, point, candidate_point)
        else:
            candidate_state[0][1] = point[0]
            candidate_state[1][1] = point[1]
            candidate_point.set_data(candidate_state)

        update_arc(candidate_arc, [hull_state[0][-1], hull_state[1][-1]], value)

        angle_text.set_text(
            f"Cur Angle: {value:.5f}\nMin Seen : {f'{min_angle:.5f}' if min_angle != 2 * math.pi else ''}"
        )
        angle_text.set_color("white")
        angle_text.set_visible(True)

    elif event == "SELECTED":
        if len(selected_state[0]) == 1:
            add_point(selected_state, point, selected_point)
        else:
            selected_state[0][1] = point[0]
            selected_state[1][1] = point[1]
            selected_point.set_data(selected_state)

        update_arc(selected_arc, [hull_state[0][-1], hull_state[1][-1]], value)

        min_angle = value
        angle_text.set_text(
            f"Cur Angle: {value:.5f}\nMin Seen : {f'{min_angle:.5f}' if min_angle != 2 * math.pi else ''}"
        )
        angle_text.set_color(PASTEL_INDIGO)
        angle_text.set_visible(True)

    elif event == "OUTPUT":
        angle_text.set_visible(False)

        if point[0] == hull_state[0][0] and point[1] == hull_state[1][0]:
            add_point(hull_state, point, hull_points)
            set_point(candidate_state, point, candidate_point)
            set_point(selected_state, point, selected_point)

        add_point(final_hull_state, point, final_hull_points)
        
    return (
        angle_text,
        candidate_arc,
        candidate_point,
        extension_points,
        final_hull_points,
        hull_points,
        input_points,
        selected_arc,
        status_text
    )


# ============== #
# Save Animation #
# ============== #
animation = FuncAnimation(
    fig,
    update,
    frames=len(frames)+1,
    interval=1000,
    blit=True,
    repeat=False
)

animation.save(
    "output/jarvis_march_angle.mp4",
    writer="ffmpeg",
    fps=2
)
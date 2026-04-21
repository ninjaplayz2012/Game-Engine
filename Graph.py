import subprocess
import plotly.graph_objects as go
import re

result = subprocess.run(
    ["powershell.exe", "-Command", ". .\\build.ps1; BuildOpenGL"],
    capture_output=True,
    text=True,
)

if result.stderr:
    print(result.stderr)


def ReadLines(String: str):
    XData = []
    YData = []
    ZData = []

    regex = re.compile(
        r"(([0-9\.\-]+?), ([0-9\.\-]+?), ([0-9\.]+))", flags=re.MULTILINE | re.UNICODE
    )

    for Match in regex.finditer(String):
        XData.append(float(Match.group(2)))
        YData.append(float(Match.group(3)))
        ZData.append(float(Match.group(4)))

    return XData, YData, ZData


if __name__ == "__main__" and not result.stderr:
    Output = result.stdout
    XData, YData, ZData = ReadLines(Output)

    fig = go.Figure(
        data=[
            # go.Scatter3d(
            #     x=XData,
            #     y=YData,
            #     z=ZData,
            #     mode="lines",
            #     marker=dict(size=4, color="green", opacity=0.8),
            # ),
            
            go.Scatter(
                x=ZData,
                y=YData,
                mode="lines",
                marker=dict(size=4, color="green", opacity=0.8),
            ),
            
        #     go.Scatter(
        #         x=ZData,
        #         y=XData,
        #         mode="lines",
        #         marker=dict(size=4, color="green", opacity=0.8)
        #     )
        ]
    )

    fig.update_layout(
        title="Position change over time",
        scene=dict(
            xaxis_title="X Position",
            yaxis_title="Y Position",
            zaxis_title="Time",
        ),
    )

    fig.show()

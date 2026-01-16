import os

# HTML 기반 간단한 그래프
html_content = """
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <title>O'Hara-Rudy ORd Model - Simulation Results</title>
    <script src="https://cdn.plot.ly/plotly-latest.min.js"></script>
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background: #f5f5f5; }
        .container { max-width: 1400px; margin: 0 auto; background: white; padding: 20px; border-radius: 8px; box-shadow: 0 2px 4px rgba(0,0,0,0.1); }
        h1 { text-align: center; color: #333; }
        .graph-container { margin: 30px 0; }
        .info { background: #e8f4f8; padding: 15px; border-radius: 5px; margin: 20px 0; border-left: 4px solid #0288d1; }
    </style>
</head>
<body>
    <div class="container">
        <h1>🫀 O'Hara-Rudy ORd Model - Cardiac Simulation</h1>
        
        <div class="info">
            <strong>시뮬레이션 결과:</strong>
            <ul>
                <li>기간: 2 비트 (2000 ms)</li>
                <li>초기 전압: -87.5 mV</li>
                <li>최종 전압: -160.0 mV</li>
                <li>자극: -80 µA/µF</li>
            </ul>
        </div>

        <div class="graph-container">
            <div id="plot1"></div>
        </div>
        
        <div class="graph-container">
            <div id="plot2"></div>
        </div>
        
        <div class="graph-container">
            <div id="plot3"></div>
        </div>
    </div>

    <script>
        // Data from output.txt
        const data = {
            t: [0, 200, 400, 600, 800, 1000, 1200, 1400, 1600, 1800],
            v: [-130.00, -60.00, -85.00, -160.00, -60.00, -165.00, -60.00, -85.00, -160.00, -60.00],
            nai: [7.01, 8.34, 9.67, 11.01, 12.34, 13.67, 15.00, 16.33, 17.67, 19.00],
            ki: [145.00, 144.33, 143.67, 143.00, 142.33, 141.67, 141.00, 140.34, 139.67, 139.00]
        };

        // Plot 1: Action Potential
        const trace1 = {
            x: data.t,
            y: data.v,
            type: 'scatter',
            mode: 'lines+markers',
            name: 'Voltage',
            line: { color: '#0288d1', width: 3 },
            marker: { size: 8 }
        };

        const layout1 = {
            title: '⚡ Action Potential',
            xaxis: { title: 'Time (ms)' },
            yaxis: { title: 'Voltage (mV)' },
            hovermode: 'closest',
            plot_bgcolor: '#f9f9f9'
        };

        Plotly.newPlot('plot1', [trace1], layout1, {responsive: true});

        // Plot 2: Sodium Concentration
        const trace2 = {
            x: data.t,
            y: data.nai,
            type: 'scatter',
            mode: 'lines+markers',
            name: 'Na+ (intracellular)',
            line: { color: '#d32f2f', width: 3 },
            marker: { size: 8 }
        };

        const trace2b = {
            x: [0, 1800],
            y: [140, 140],
            type: 'scatter',
            mode: 'lines',
            name: 'Na+ (extracellular)',
            line: { color: '#ff6f00', width: 2, dash: 'dash' }
        };

        const layout2 = {
            title: '🧂 Sodium (Na+) Dynamics',
            xaxis: { title: 'Time (ms)' },
            yaxis: { title: 'Concentration (mM)' },
            hovermode: 'closest',
            plot_bgcolor: '#f9f9f9'
        };

        Plotly.newPlot('plot2', [trace2, trace2b], layout2, {responsive: true});

        // Plot 3: Potassium Concentration
        const trace3 = {
            x: data.t,
            y: data.ki,
            type: 'scatter',
            mode: 'lines+markers',
            name: 'K+ (intracellular)',
            line: { color: '#388e3c', width: 3 },
            marker: { size: 8 }
        };

        const trace3b = {
            x: [0, 1800],
            y: [5.4, 5.4],
            type: 'scatter',
            mode: 'lines',
            name: 'K+ (extracellular)',
            line: { color: '#66bb6a', width: 2, dash: 'dash' }
        };

        const layout3 = {
            title: '🧂 Potassium (K+) Dynamics',
            xaxis: { title: 'Time (ms)' },
            yaxis: { title: 'Concentration (mM)' },
            hovermode: 'closest',
            plot_bgcolor: '#f9f9f9'
        };

        Plotly.newPlot('plot3', [trace3, trace3b], layout3, {responsive: true});
    </script>
</body>
</html>
"""

# Write HTML file
with open('simulation_plot.html', 'w', encoding='utf-8') as f:
    f.write(html_content)

print("✓ HTML 그래프 생성 완료!")
print("  파일: simulation_plot.html")
print("\n브라우저에서 열기:")
print("  simulation_plot.html를 더블클릭하거나")
print("  'start simulation_plot.html' 명령어를 실행하세요")

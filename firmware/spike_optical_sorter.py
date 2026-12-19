from hub import port, light_matrix
import runloop
import motor
import color_sensor
import color

# Gravity Chute Port Mapping (Matches Physical Prototype Photo)
# Port B: Color Sensor (mounted on turquoise arch over slope exit)
# Port E: Medium Motor (diverter gate: right = Grade A Cold Hub, left = Grade B Date Dibs)

async def main():
    await motor.run_to_absolute_position(port.E, 0, 500)
    light_matrix.show_image(light_matrix.IMAGE_HAPPY)

    while True:
        detected = color_sensor.color(port.B)

        # Grade A: Red / Dark Ripe Crate -> Swing Right to Solar Cold-Storage Base
        if detected in (color.RED, color.BLACK, color.MAGENTA):
            light_matrix.write("A")
            await motor.run_to_absolute_position(port.E, 45, 600)
            await runloop.sleep_ms(1500)
            await motor.run_to_absolute_position(port.E, 0, 500)

        # Grade B: Yellow / Light Crate -> Swing Left to Al Mirfa Date Dibs Tray
        elif detected in (color.YELLOW, color.WHITE):
            light_matrix.write("B")
            await motor.run_to_absolute_position(port.E, -45, 600)
            await runloop.sleep_ms(1500)
            await motor.run_to_absolute_position(port.E, 0, 500)

        await runloop.sleep_ms(60)

runloop.run(main())

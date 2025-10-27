/*
 * Copyright (C) 2017-2025 Heinrich Heine University Düsseldorf,
 * Institute of Computer Science, Department Operating Systems
 * Main developers: Christian Gesse <christian.gesse@hhu.de>, Fabian Ruhland <ruhland@hhu.de>
 * Original development team: Burak Akguel, Christian Gesse, Fabian Ruhland, Filip Krakowski, Michael Schöttner
 * This project has been supported by several students.
 * A full list of integrated student theses can be found here: https://github.com/hhuOS/hhuOS/wiki/Student-theses
 *
 * This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any
 * later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>
 */


#include "async/Thread.h"
#include "kepler/WindowManagerPipe.h"
#include "kepler/Protocol.h"
#include "kepler/Window.h"
#include "graphic/Colors.h"
#include "time/Timestamp.h"

int32_t main([[maybe_unused]] int32_t argc, char *argv[]) {
    auto pipe = Kepler::WindowManagerPipe();
    const auto window = Kepler::Window(320, 240, argv[0], pipe);
    const auto &lfb = window.getFrameBuffer();

    while (true) {
        lfb.fillSquare(10, 10, 100, Util::Graphic::Colors::HHU_BLUE);
        window.flush();

        Util::Async::Thread::sleep(Util::Time::Timestamp::ofSeconds(1));

        lfb.fillSquare(10, 10, 100, Util::Graphic::Colors::HHU_GREEN);
        window.flush();

        Util::Async::Thread::sleep(Util::Time::Timestamp::ofSeconds(1));
    }

    return 0;
}

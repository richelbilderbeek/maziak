#!/usr/bin/env python3
"""Check that the WebAssembly build of the game starts in a browser.

Usage: python3 check_wasm_build.py FOLDER

FOLDER must contain the 'index.html' of the WebAssembly build.
Opens the game in headless Chrome, takes a screenshot of the menu,
presses 'S' to start a game and takes a screenshot of the maze.
Fails if the page has errors, if the screenshots show nothing
if there is no music or if the about screen does not link to the website.
"""
import functools
import http.server
import io
import sys
import threading

from PIL import Image
from playwright.sync_api import TimeoutError, sync_playwright

folder = sys.argv[1]
handler = functools.partial(http.server.SimpleHTTPRequestHandler, directory=folder)
server = http.server.ThreadingHTTPServer(("127.0.0.1", 8123), handler)
threading.Thread(target=server.serve_forever, daemon=True).start()

problems = []


def n_colors(png_bytes):
    """Count the number of different colors in a screenshot."""
    image = Image.open(io.BytesIO(png_bytes)).convert("RGB")
    return len(image.getcolors(maxcolors=1 << 24))


with sync_playwright() as p:
    browser = p.chromium.launch(channel="chrome", args=["--use-gl=swiftshader", "--enable-unsafe-swiftshader"])
    page = browser.new_page(viewport={"width": 800, "height": 720})
    page.on("console", lambda m: print(f"console.{m.type}: {m.text}"))
    page.on("pageerror", lambda e: problems.append(f"page error: {e}"))
    page.goto("http://127.0.0.1:8123/index.html")

    # Wait until Qt has created the canvas the game draws on
    page.wait_for_selector("canvas", state="attached", timeout=120_000)
    page.wait_for_timeout(5_000)
    menu = page.screenshot(path="menu.png")
    print(f"Menu screenshot has {n_colors(menu)} colors")
    if n_colors(menu) < 10:
        problems.append("the menu screenshot is (nearly) blank")

    # The music may only start after a key press or click
    page.mouse.click(400, 5)
    page.wait_for_timeout(1_000)
    is_playing = "Boolean(window.maziakMusic) && !window.maziakMusic.paused"
    if not page.evaluate(is_playing):
        problems.append("there is no music in the menu")
    menu_track = page.evaluate("window.maziakMusic ? window.maziakMusic.src : ''")

    # The about screen has a blue link to the website
    page.keyboard.press("a")
    page.wait_for_timeout(2_000)
    about = Image.open(io.BytesIO(page.screenshot(path="about.png"))).convert("RGB")
    link = [
        (x, y)
        for y in range(about.height)
        for x in range(about.width)
        if about.getpixel((x, y)) == (0, 0, 255)
    ]
    if link:
        try:
            with page.expect_popup(timeout=20_000) as popup:
                page.mouse.click(*link[len(link) // 2])
            print(f"The about screen links to {popup.value.url}")
            popup.value.close()
        except TimeoutError:
            problems.append("clicking the link in the about screen does nothing")
    else:
        problems.append("the about screen has no link")
    page.keyboard.press("Escape")
    page.wait_for_timeout(1_000)

    # Start a game
    page.mouse.click(400, 360)
    page.keyboard.press("s")
    page.wait_for_timeout(5_000)
    maze = page.screenshot(path="maze.png")
    print(f"Maze screenshot has {n_colors(maze)} colors")
    # The maze only uses a few colors, so compare with the menu instead
    if maze == menu:
        problems.append("pressing 'S' did not change the screen")

    if not page.evaluate(is_playing):
        problems.append("there is no music in the maze")
    if page.evaluate("window.maziakMusic ? window.maziakMusic.src : ''") == menu_track:
        problems.append("the maze has the same music as the menu")

    browser.close()

server.shutdown()
for problem in problems:
    print(f"ERROR: {problem}")
sys.exit(1 if problems else 0)

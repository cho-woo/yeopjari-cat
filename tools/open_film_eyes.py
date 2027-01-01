#!/usr/bin/env python3
"""Open the eyes that the walking, jumping and stopping films shut in passing.

The films blink as the cat gets up to walk, twice in a jump and (the tuxedo) at the end of a
sudden stop, and they draw a blink as a heavy lid and then a flat line. For a third of a second a
cat on the move looks bored or cross (- -), and it does so every time it sets off. A real cat
narrows its eyes when it rests and trusts, or when something hurts; one that is up and going
somewhere has them open.

For each blink this takes the open eyes of the last settled frame before it and of the first
after it, follows the face through the frames between (the fur of the face is lined up from
frame to frame, with the eyes left out of the comparison), and lays the open eyes over the
lids: the first pair up to the middle of the blink, the second from there. Only colour inside
the eye changes; no outline, size or anchor does. Films where shut eyes are the acting (a nap,
a yawn, a pleased squint) are not touched.

tools/open_film_eyes.json holds where both eyes are in every frame of these films, measured
from the frame's anchor (null where an eye is shut). The cream and tuxedo sheets are opened
from it. The odd-eyed coat is not painted here: its frames are made again from the opened
cream frames by the same steps that made them (pack_video_actions.eye_material and
snow_material), so its gold and blue eyes stay where they belong.

Run it again and nothing changes: a blink whose frames already show open eyes is left.
Afterwards run tools/import_care_sprites.py and tools/import_styled_sprites.py to refresh the
generated lists.
"""
import argparse
import hashlib
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image
from scipy import ndimage

ROOT = Path(__file__).resolve().parents[1]
VIDEO = ROOT / 'assets/video-actions'
STYLED = ROOT / 'assets/styled-sprites'
EYES = Path(__file__).with_suffix('.json')
CANVAS, ORIGIN = 640, 320
CLIPS = ['walk', 'jump', 'brake']
LONGEST = 12    # frames: a longer run of shut eyes is acting, not a blink
SETTLE = 9      # frames looked at on either side of a blink for the lids going down and coming up
GROW = 1.3      # how far past the tracked eye the open eye is laid: its rim, not the fur beside it
SHUT = 20       # how much a shut eye differs from the open one, per colour of 255; under this the tracker only lost an open eye
STEP = 8        # how far the face may move from one frame to the next, in pixels


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def read(path):
    return json.loads(Path(path).read_text(encoding='utf-8'))


def write(path, value):
    Path(path).write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n', encoding='utf-8', newline='\n')


def placed(cell, anchor):
    canvas = np.zeros((CANVAS, CANVAS, 4), np.float32)
    x, y = ORIGIN - anchor[0], ORIGIN - anchor[1]
    canvas[y:y + cell.shape[0], x:x + cell.shape[1]] = cell
    return canvas


def eyes_of(row):
    """Both eyes of a frame on the shared canvas, [(x, y, r), (x, y, r)], or None when one is shut."""
    return [(row[k * 3] + ORIGIN, row[k * 3 + 1] + ORIGIN, row[k * 3 + 2]) for k in range(2)] if row else None


def ellipses(eyes, grow, box):
    x0, y0, x1, y1 = box
    yy, xx = np.mgrid[y0:y1, x0:x1]
    mask = np.zeros(xx.shape, np.float32)
    for x, y, r in eyes:
        d = np.hypot((xx - x) / (r * grow * 1.08), (yy - y) / (r * grow))
        mask = np.maximum(mask, np.clip((1.12 - d) / .24, 0, 1))
    return mask


def face_box(eyes, margin):
    r = max(e[2] for e in eyes)
    box = (min(e[0] for e in eyes) - 2.6 * r, min(e[1] for e in eyes) - 3.2 * r, max(e[0] for e in eyes) + 2.6 * r, max(e[1] for e in eyes) + 2.6 * r)
    return [int(np.clip(round(v), margin + 1, CANVAS - margin - 2)) for v in box]


def step(source, target, eyes):
    """How far the face moved from source to target, from its fur: (dx, dy) and how well it matched."""
    x0, y0, x1, y1 = face_box(eyes, STEP)
    weight = (source[y0:y1, x0:x1, 3] > 200) * (ellipses(eyes, 1.75, (x0, y0, x1, y1)) <= 0)
    patch = source[y0:y1, x0:x1, :3]
    scores = {}
    for dy in range(-STEP, STEP + 1):
        for dx in range(-STEP, STEP + 1):
            there = target[y0 + dy:y1 + dy, x0 + dx:x1 + dx]
            both = weight * (there[..., 3] > 200)
            if both.sum() >= weight.sum() * .7:
                scores[(dx, dy)] = (np.abs(there[..., :3] - patch).sum(-1) * both).sum() / both.sum() / 3
    best = min(scores, key=scores.get)
    fine = []
    for axis in ((1, 0), (0, 1)):
        a, b, c = scores.get((best[0] - axis[0], best[1] - axis[1])), scores.get((best[0] + axis[0], best[1] + axis[1])), scores[best]
        curve = a - 2 * c + b if a is not None and b is not None else 0
        fine.append(float(np.clip(.5 * (a - b) / curve, -.5, .5)) if curve > 1e-6 else 0.)
    return (best[0] + fine[0], best[1] + fine[1]), scores[best]


def sample(source, box, shift):
    """The part of source that lands on box when source is moved by shift."""
    x0, y0, x1, y1 = box
    yy, xx = np.mgrid[y0:y1, x0:x1].astype(np.float32)
    coords = [yy - shift[1], xx - shift[0]]
    return np.stack([ndimage.map_coordinates(source[..., k], coords, order=3, mode='constant') for k in range(4)], -1)


def blinks(eyes, sizes):
    """Runs of frames with shut eyes that are a blink: (first, last, open frame before, open frame after)."""
    shut = [e is None for e in eyes]
    runs, start = [], None
    for index, value in enumerate(shut + [False]):
        if value and start is None:
            start = index
        elif not value and start is not None:
            if runs and start - runs[-1][1] <= 3:
                runs[-1][1] = index - 1    # a frame or two tracked in the middle of one blink
            else:
                runs.append([start, index - 1])
            start = None
    found = []
    for first, last in runs:
        if last == first or last - first >= LONGEST:
            continue    # one frame is the tracker missing an eye, not a blink

        def settled(edge, way):
            index = edge + way
            for _ in range(SETTLE):
                if not (0 <= index < len(eyes) and 0 <= index + 2 * way < len(eyes)):
                    return None
                a, b, c = sizes[index], sizes[index + way], sizes[index + 2 * way]
                if a > 0 and b > 0 and c > 0 and abs(a - b) < .035 * b and abs(a - c) < .06 * c:
                    return index
                index += way
            return None

        before, after = settled(first, -1), settled(last, 1)
        if before is not None and after is not None:
            found.append((first, last, before, after))
    return found


def open_clip(key, cells, anchors, rows, report):
    """Lay open eyes over the blinks of one film. cells are views into the sheet; returns the frames changed."""
    eyes = [eyes_of(row) for row in rows]
    sizes = [e[0][2] + e[1][2] if e else 0 for e in eyes]
    changed = []
    for first, last, before, after in blinks(eyes, sizes):
        canvas = {i: placed(cells[i].astype(np.float32), anchors[i]) for i in range(before, after + 1)}
        # Follow the face from frame to frame. Its eyes are carried along for the next comparison.
        moved, worst, here = {before: (0., 0.)}, 0, eyes[before]
        for index in range(before + 1, after + 1):
            (dx, dy), score = step(canvas[index - 1], canvas[index], here)
            worst = max(worst, score)
            moved[index] = (moved[index - 1][0] + dx, moved[index - 1][1] + dy)
            here = [(x + dx, y + dy, r) for x, y, r in here]
        # The head also turns, so each eye ends a little off where the face alone would put it.
        # That rest is spread evenly over the blink.
        drift = [(eyes[after][k][0] - eyes[before][k][0] - moved[after][0], eyes[after][k][1] - eyes[before][k][1] - moved[after][1]) for k in range(2)]
        if worst > 40 or max(np.hypot(*d) for d in drift) > 1.2 * max(e[2] for e in eyes[before]):
            report.append(f'{key} blink {first}-{last}: face not followed (match {worst:.0f}, drift {drift}), left')
            continue
        laid, most = [], 0
        for index in range(before + 1, after):
            s = (index - before) / (after - before)
            # One pair up to the middle and the other from there: mixed, two eyes of different shapes show as a double rim.
            mix = 0. if s < .5 else 1.
            result = canvas[index].copy()
            for k in range(2):
                bx, by, br = eyes[before][k]
                ax, ay, ar = eyes[after][k]
                x, y, r = bx + moved[index][0] + s * drift[k][0], by + moved[index][1] + s * drift[k][1], br + (ar - br) * s
                box = [int(np.floor(x - 2.2 * r)), int(np.floor(y - 2.2 * r)), int(np.ceil(x + 2.2 * r)) + 1, int(np.ceil(y + 2.2 * r)) + 1]
                old = sample(canvas[before], box, (x - bx, y - by))
                new = sample(canvas[after], box, (x - ax, y - ay))
                there = result[box[1]:box[3], box[0]:box[2]]
                mask = ellipses([(x, y, r)], GROW, box) * (there[..., 3] > 250)
                mask = mask * np.where(mix < 1, old[..., 3] > 250, True) * np.where(mix > 0, new[..., 3] > 250, True)
                eye = old[..., :3] * (1 - mix) + new[..., :3] * mix
                if (mask > .5).any():
                    most = max(most, float(np.abs(eye - there[..., :3]).mean(-1)[mask > .5].mean()))
                there[..., :3] = np.clip(eye, 0, 255) * mask[..., None] + there[..., :3] * (1 - mask[..., None])
            laid.append((index, result))
        if most < SHUT:
            report.append(f'{key} {first}-{last}: the eyes are open there (differ by {most:.0f}), left')
            continue
        for index, result in laid:
            cell, ox, oy = cells[index], ORIGIN - anchors[index][0], ORIGIN - anchors[index][1]
            fresh = np.rint(result[oy:oy + cell.shape[0], ox:ox + cell.shape[1], :3]).astype(np.uint8)
            if not np.array_equal(fresh, cell[..., :3]):
                cell[..., :3] = fresh
                changed.append(index)
        report.append(f'{key} blink {first}-{last}: open eyes of {before} and {after} laid on {before + 1}-{after - 1} (match {worst:.0f}, differ by {most:.0f})')
    return changed


def load(path):
    with Image.open(path) as image:
        if image.mode != 'RGBA':
            raise ValueError(f'{path} is not RGBA')
        return np.array(image)


def save(pixels, path):
    """Write the sheet as RGBA8 and prove that it reads back as the same pixels."""
    Image.fromarray(pixels, 'RGBA').save(path, 'PNG', optimize=True)
    try:
        import oxipng    # pip install pyoxipng: the sheets ship as oxipng --nx -o 3
        oxipng.optimize(path, level=3, color_type_reduction=False, bit_depth_reduction=False, palette_reduction=False, grayscale_reduction=False)
    except ImportError:
        pass
    if Path(path).read_bytes()[24:26] != bytes([8, 6]) or not np.array_equal(load(path), pixels):
        raise ValueError(f'{path} did not keep its pixels')


def cells_of(sheet, frames):
    return [sheet[y:y + h, x:x + w] for x, y, w, h in (f['rect'] for f in frames)]


def snowdrop(clip, entry, resource, cream_path, frames_changed, iris, report):
    """Make the odd-eyed coat's changed frames again from the opened cream frames, as the packer made them."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import pack_video_actions as packer
    snow_path = STYLED / f'c10-r{resource}.png'
    mask_path = STYLED / 'odd-eye-masks' / snow_path.name
    snow, masks = load(snow_path), np.array(Image.open(mask_path).convert('L'))
    annotations = next(a for a in iris['atlases'] if a['base_resource_id'] == resource)['frames']
    identity = packer.IDENTITY['clips'].get(clip, {})
    with Image.open(cream_path) as cream:
        cream = cream.convert('RGBA')
        for index in frames_changed:
            frame = entry['frames'][index]
            x, y, w, h = frame['rect']
            eyes, local_mask = packer.eye_material(cream, frame['rect'], clip)
            painted, checks = packer.snow_material(cream.crop((x, y, x + w, y + h)), local_mask, None,
                bool(identity.get('strict_pink_skin')), jump_anchor_x=frame['anchor'][0] if clip == 'jump' else None,
                closed_eye_skin=bool(identity.get('closed_eye_skin_guard')))
            if not checks['alpha_exact'] or not checks['skin_rgb_exact']:
                raise ValueError(f'odd-eyed {clip} frame {index} changed outline or skin: {checks}')
            if [e['material'] for e in eyes] != ['gold', 'blue']:
                raise ValueError(f'odd-eyed {clip} frame {index}: eyes found {[e["material"] for e in eyes]}')
            snow[y:y + h, x:x + w] = np.asarray(painted)
            masks[y:y + h, x:x + w] = local_mask
            if annotations[index]['frame'] != index:
                raise ValueError('odd-eye frame list out of order')
            annotations[index]['eyes'] = eyes
    save(snow, snow_path)
    Image.fromarray(masks, 'L').save(mask_path)
    report.append(f'odd-eyed {clip}: frames {frames_changed} made again from the cream sheet')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--clips', nargs='*', default=CLIPS)
    args = parser.parse_args()
    rows = read(EYES)
    manifest = read(VIDEO / 'manifest.json')
    styles = read(STYLED / 'manifest.json')
    iris = read(STYLED / 'odd-eye-iris-regions.json')
    report, touched = [], False
    for clip in args.clips:
        entry = next(c for c in manifest['clips'] if c['clip'] == clip)
        cream_path = VIDEO / entry['source']
        tuxedo_path = VIDEO / entry['source'].replace('cream-', 'tuxedo-')
        tuxedo_style = next(s for s in styles['atlases'] if s['character'] == 8 and s['base_source'] == cream_path.relative_to(ROOT).as_posix())
        resource = tuxedo_style['base_resource_id']
        styled_path = STYLED / tuxedo_style['source']

        cream = load(cream_path)
        opened = open_clip(f'cream {clip}', cells_of(cream, entry['frames']), [f['anchor'] for f in entry['frames']], rows[f'cream-{clip}'], report)
        if opened:
            save(cream, cream_path)
            snowdrop(clip, entry, resource, cream_path, opened, iris, report)
            touched = True

        tuxedo = load(tuxedo_path)
        if not np.array_equal(tuxedo, load(styled_path)):
            raise ValueError(f'{tuxedo_path.name} and {styled_path.name} differ')
        anchors = tuxedo_style.get('anchors', [f['anchor'] for f in entry['frames']])
        if open_clip(f'tuxedo {clip}', cells_of(tuxedo, entry['frames']), anchors, rows[f'tuxedo-{clip}'], report):
            save(tuxedo, tuxedo_path)
            styled_path.write_bytes(tuxedo_path.read_bytes())
            touched = True
    for line in report:
        print(line)
    if not touched:
        print('nothing to open')

    # Every list that names a sheet by its bytes follows the sheets.
    for entry in manifest['clips']:
        entry['sha256'] = sha(VIDEO / entry['source'])
    write(VIDEO / 'manifest.json', manifest)
    for entry in styles['atlases']:
        entry['sha256'] = sha(STYLED / entry['source'])
        entry['base_sha256'] = sha(ROOT / entry['base_source'])
    write(STYLED / 'manifest.json', styles)
    write(STYLED / 'odd-eye-iris-regions.json', iris)
    policy = read(STYLED / 'odd-eye-policy.json')
    for entry in policy['atlases']:
        entry['input_sha256'] = sha(ROOT / entry['base_source'])
        entry['output_sha256'] = sha(STYLED / entry['source'])
        if 'iris_mask' in entry:
            entry['iris_mask_sha256'] = sha(STYLED / entry['iris_mask'])
    write(STYLED / 'odd-eye-policy.json', policy)
    proof = read(VIDEO / 'provenance.json')
    for record in proof['files']:
        record['sha256'] = sha(VIDEO / record['path'])
    proof['manifest_sha256'] = sha(VIDEO / 'manifest.json')
    write(VIDEO / 'provenance.json', proof)


if __name__ == '__main__':
    main()

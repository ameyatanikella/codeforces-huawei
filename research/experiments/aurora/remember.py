# Reuse the three boundary keys on failed repairs, retaining the
# original debt bounds. Context can change within the same endpoint
# pair, so allow more credit or a changed set of joins to override a miss.
exec((Path(__file__).parent/'recycle.py').read_text().split('# Use the existing debt')[0])

# Print the header fields, every comment and the attachment list of one or more Bugzilla XML exports
# (data only). code/fetch_third_party.sh uses it for GCC PR 57916 and 58437 (Section 2.3) and writes
# third_party/bugzilla/pr<N>_dump.txt.
#   usage: python3 -I code/checks_libs/dump_bugzilla.py BUG.xml [...] > dump.txt
import sys, xml.etree.ElementTree as ET
for path in sys.argv[1:]:
    bug = ET.parse(path).getroot().find('bug')
    print('=' * 100); print(path)
    for f in ('bug_id', 'creation_ts', 'short_desc', 'delta_ts', 'product', 'component', 'version',
              'bug_status', 'resolution', 'dup_id', 'priority', 'bug_severity', 'keywords', 'see_also'):
        for e in bug.findall(f):
            print(f'{f}: {e.text}')
    r = bug.find('reporter'); print('reporter:', r.get('name'), '<' + (r.text or '') + '>')
    a = bug.find('assigned_to'); print('assigned_to:', a.get('name'))
    for i, c in enumerate(bug.findall('long_desc')):
        who = c.find('who')
        print('-' * 100)
        print(f"comment {i} | {who.get('name')} | {c.findtext('bug_when')}")
        print(c.findtext('thetext'))
    for att in bug.findall('attachment'):
        print('attachment:', att.findtext('attachid'), att.findtext('date'), att.findtext('desc'), att.findtext('filename'))

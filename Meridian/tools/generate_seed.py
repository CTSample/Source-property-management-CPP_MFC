#!/usr/bin/env python
"""Generate database/seed/*.csv and database/{sqlserver,jet}/seed.sql (tooling only).

Deterministic (fixed random seed).  All data is FAKE demo data (company names, phones use 555 numbers).

Password hashing contract shared with MdmsCommon CCrypto::HashPassword():
    hash = lowercase-hex( MD5( salt + password ) )     salt = ASCII, 16 chars, fixed per demo user
    salt = first 16 hex chars of MD5("mdms-demo:" + UserName)    (demo only; real users get random salts)
Demo password for every seeded account: Demo#2001
"""
import csv
import hashlib
import os
import random
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import schema_def as S
from projects import ROOT

DEMO_PASSWORD = 'Demo#2001'
STAMP = '2001-01-02 08:00:00'
rnd = random.Random(20010914)


def demo_salt(user):
    return hashlib.md5(('mdms-demo:' + user).encode('ascii')).hexdigest()[:16]


def pw_hash(salt, pw=DEMO_PASSWORD):
    return hashlib.md5((salt + pw).encode('ascii')).hexdigest()


DATA = {}   # table -> list of dict


def add(table, **row):
    DATA.setdefault(table, []).append(row)
    return len(DATA[table])


def d(y, m, dd):
    return '%04d-%02d-%02d 00:00:00' % (y, m, dd)


# ---------------------------------------------------------------- reference
add('SCHEMA_VERSION', VersionNo='1.0.0', AppliedAt=STAMP, Notes='Initial demo seed')
WH = [('WH01', 'Chicago Main DC', '4100 Industrial Pkwy', 'Chicago', 'IL', '60632'),
      ('WH02', 'Dallas Regional DC', '880 Commerce Dr', 'Dallas', 'TX', '75201'),
      ('WH03', 'Atlanta Cross-Dock', '215 Freight Ln', 'Atlanta', 'GA', '30301')]
for c, n, a, ci, r, p in WH:
    add('WAREHOUSE', Code=c, Name=n, Address1=a, City=ci, Region=r, PostalCode=p, IsActive=1)
bins = {}
for wi in range(1, 4):
    for aisle in 'ABC':
        for rack in ('01', '02', '03'):
            bid = add('BIN_LOCATION', WarehouseId=wi, Code='%s-%s-1' % (aisle, rack), Aisle=aisle, Rack=rack,
                      Shelf='1', IsActive=1)
            bins.setdefault(wi, []).append(bid)

UOMS = [('EA', 'Each'), ('BX', 'Box'), ('CS', 'Case'), ('PK', 'Pack'), ('PL', 'Pallet'), ('LB', 'Pound'), ('FT', 'Foot')]
for c, n in UOMS:
    add('UNIT_OF_MEASURE', Code=c, Description=n)
UOM = dict((c, i + 1) for i, (c, _) in enumerate(UOMS))

TAX = [('STD', 'Standard sales tax 7.25%', 0.0725, 0), ('RED', 'Reduced rate 4.00%', 0.04, 0), ('EXEMPT', 'Tax exempt', 0, 1)]
for c, n, r, e in TAX:
    add('TAX_CODE', Code=c, Description=n, Rate=r, IsExempt=e)

TERMS = [('NET30', 'Net 30 days', 30, 0, 0), ('NET15', 'Net 15 days', 15, 0, 0), ('2/10N30', '2% 10 days, net 30', 30, 0.02, 10),
         ('COD', 'Cash on delivery', 0, 0, 0), ('NET60', 'Net 60 days', 60, 0, 0)]
for c, n, due, dp, dd in TERMS:
    add('PAYMENT_TERMS', Code=c, Description=n, DueDays=due, DiscountPct=dp, DiscountDays=dd)

REASONS = [('ADJ_COUNT', 'ADJUST', 'Stock-take correction'), ('ADJ_DAMAGE', 'ADJUST', 'Damaged in warehouse'),
           ('ADJ_LOSS', 'ADJUST', 'Lost / missing'), ('RET_DEFECT', 'RETURN', 'Defective on arrival'),
           ('RET_WRONG', 'RETURN', 'Wrong item shipped'), ('RET_OVER', 'RETURN', 'Customer over-ordered'),
           ('HOLD_CREDIT', 'HOLD', 'Credit limit exceeded'), ('HOLD_OVERDUE', 'HOLD', 'Overdue invoices'),
           ('XFER_BAL', 'TRANSFER', 'Stock balancing')]
for c, cat, n in REASONS:
    add('REASON_CODE', Code=c, Category=cat, Description=n)

for p in range(1, 13):
    last = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31][p - 1]
    add('FISCAL_PERIOD', PeriodNo=p, FiscalYear=2001, StartDate=d(2001, p, 1), EndDate=d(2001, p, last),
        Status='CLOSED' if p < 8 else 'OPEN')

SEQS = [('ORDER', 'SO', 1001, 6), ('QUOTE', 'QT', 1, 6), ('PICK', 'PK', 1, 6), ('SHIP', 'SH', 1, 6),
        ('INVOICE', 'IN', 5001, 6), ('CREDIT', 'CN', 1, 6), ('PO', 'PO', 2001, 6), ('RECEIPT', 'GR', 1, 6),
        ('PAYMENT', 'PY', 1, 6), ('RETURN', 'RA', 1, 6), ('CUSTOMER', 'C', 1001, 5), ('SUPPLIER', 'S', 101, 4)]
for k, p, n, pad in SEQS:
    add('NUMBER_SEQUENCE', SeqKey=k, Prefix=p, NextValue=n, Padding=pad)

PARAMS = [('General', 'Company.Name', 'Meridian Distribution Co.', 'STRING', 'Company name on documents'),
          ('General', 'Company.Currency', 'USD', 'STRING', 'Reporting currency'),
          ('General', 'Session.IdleMinutes', '30', 'INT', 'Idle logout minutes'),
          ('General', 'Session.WarnSeconds', '60', 'INT', 'Warning before idle logout'),
          ('Security', 'Login.MaxFailures', '5', 'INT', 'Failed logins before lockout'),
          ('Security', 'Password.MinLength', '6', 'INT', 'Minimum password length'),
          ('Sales', 'Order.AllowBackorder', 'TRUE', 'BOOL', 'Allow partial allocation with back-order'),
          ('Sales', 'Order.CreditCheck', 'TRUE', 'BOOL', 'Credit check on confirmation'),
          ('Sales', 'Order.QuoteValidDays', '30', 'INT', 'Quote validity'),
          ('Sales', 'Credit.OverdueTolerance', '10', 'INT', 'Days overdue tolerated before hold'),
          ('Sales', 'Pricing.RoundingScale', '2', 'INT', 'Decimal places for unit price'),
          ('Inventory', 'Allocation.Policy', 'FULL_ONLY', 'STRING', 'FULL_ONLY, PARTIAL or NONE'),
          ('Inventory', 'Costing.Method', 'WAVG', 'STRING', 'Weighted average costing'),
          ('Purchasing', 'PO.ApprovalThreshold', '5000.00', 'MONEY', 'POs above this need approval'),
          ('Purchasing', 'Reorder.CoverDays', '21', 'INT', 'Days of cover for suggestions'),
          ('Finance', 'Export.Layout', 'FIXED80', 'STRING', 'Accounting export layout'),
          ('Finance', 'Period.CurrentYear', '2001', 'INT', 'Current fiscal year'),
          ('Jobs', 'Edi.InboxPath', 'data\\edi\\inbox', 'STRING', 'EDI drop folder'),
          ('Jobs', 'Log.RetentionDays', '30', 'INT', 'Log retention')]
for cat, k, v, t, ds in PARAMS:
    add('SYSTEM_PARAMETER', Category=cat, ParamKey=k, ParamValue=v, DataType=t, Description=ds)

# ---------------------------------------------------------------- customers
GROUPS = [('RETAIL', 'Retail stores', 0), ('CONTRACT', 'Contractors', 0.03), ('INDUST', 'Industrial accounts', 0.05),
          ('GOVT', 'Government / education', 0.04)]
for c, n, p in GROUPS:
    add('CUSTOMER_GROUP', Code=c, Name=n, DiscountPct=p)

add('PRICE_LIST', Code='STANDARD', Name='Standard list', IsPromo=0, IsActive=1)
add('PRICE_LIST', Code='CONTRACT', Name='Contract price list', IsPromo=0, IsActive=1)
add('PRICE_LIST', Code='SPRING01', Name='Spring 2001 promotion', ValidFrom=d(2001, 3, 1), ValidTo=d(2001, 5, 31),
    IsPromo=1, IsActive=1)

CITIES = [('Chicago', 'IL', '60601', '312'), ('Dallas', 'TX', '75202', '214'), ('Atlanta', 'GA', '30303', '404'),
          ('Denver', 'CO', '80202', '303'), ('Columbus', 'OH', '43215', '614'), ('Phoenix', 'AZ', '85004', '602'),
          ('Memphis', 'TN', '38103', '901'), ('Omaha', 'NE', '68102', '402')]
CNAMES = ['Apex Hardware', 'Brightway Supply', 'Cardinal Builders', 'Delta Fastener', 'Eastside Lumber',
          'Foxglove Garden Centre', 'Granite State Tools', 'Harbor Electric', 'Ironwood Contractors',
          'Juniper Home Store', 'Keystone Plumbing', 'Lakeshore Industrial', 'Maple Street Hardware',
          'Northgate Maintenance', 'Oakridge School District', 'Pinnacle Roofing', 'Quarry Road Supply',
          'Redline Auto Parts', 'Summit Paint Co', 'Tri-County Facilities', 'Union Yard Builders',
          'Valley Farm Supply', 'Westfield Hardware', 'Yellowpine Cabinets', 'Zenith Electric']
SALES = ['J. Mercer', 'P. Alvarez', 'R. Okafor', 'T. Lindqvist']
GROUP_FOR_NAME = lambda i: 1 + (i % 4)
for i, n in enumerate(CNAMES):
    city, st, zp, ac = CITIES[i % len(CITIES)]
    gid = GROUP_FOR_NAME(i)
    exempt = 1 if gid == 4 else 0
    status = 'ON_HOLD' if i == 7 else ('INACTIVE' if i == 23 else 'ACTIVE')
    cid = add('CUSTOMER', CustomerCode='C%d' % (1001 + i), Name=n, TradeName=None, GroupId=gid, Status=status,
              TaxExempt=exempt, TaxCertNo=('EX-%05d' % (700 + i)) if exempt else None,
              BillAddr1='%d Main Street' % (100 + i * 7), BillAddr2=None, BillCity=city, BillRegion=st,
              BillPostal=zp, BillCountry='US', Phone='(%s) 555-%04d' % (ac, 1000 + i * 13), Fax=None,
              Email='orders@%s.example' % n.split()[0].lower(), Website=None, Salesperson=SALES[i % 4],
              PriceListId=2 if gid in (2, 3) else 1, TermsId=[1, 2, 3, 1, 5][i % 5],
              CreditLimit=[5000, 10000, 25000, 50000][i % 4], HoldReason='Overdue invoices' if i == 7 else None,
              Notes=None)
    add('CUSTOMER_SHIPTO', CustomerId=cid, Code='MAIN', Name=n + ' - Main', Addr1='%d Main Street' % (100 + i * 7),
        Addr2=None, City=city, Region=st, Postal=zp, Country='US', Phone=None, IsDefault=1, IsActive=1)
    if i % 3 == 0:
        add('CUSTOMER_SHIPTO', CustomerId=cid, Code='YARD', Name=n + ' - Yard', Addr1='%d Depot Road' % (900 + i),
            Addr2=None, City=city, Region=st, Postal=zp, Country='US', Phone=None, IsDefault=0, IsActive=1)
    add('CUSTOMER_CONTACT', CustomerId=cid, FullName=['Alex Doe', 'Sam Roe', 'Pat Kim', 'Lee Fox'][i % 4],
        JobTitle='Purchasing', Phone='(%s) 555-%04d' % (ac, 2000 + i), Email='purchasing@%s.example' % n.split()[0].lower(),
        IsPrimary=1)

# ---------------------------------------------------------------- suppliers / catalogue
SUPS = ['Allied Fasteners Inc', 'BlueRiver Tools', 'Continental Paint', 'DuraCable Electric', 'Evergreen Plumbing Supply',
        'FlatRock Abrasives', 'GlobalSafe Equipment', 'Hartwell Garden Products']
for i, n in enumerate(SUPS):
    city, st, zp, ac = CITIES[(i + 3) % len(CITIES)]
    add('SUPPLIER', SupplierCode='S%d' % (101 + i), Name=n, Status='ACTIVE', LeadTimeDays=[5, 7, 10, 14][i % 4],
        MinOrderValue=[250, 500, 1000][i % 3], TermsId=1 + (i % 3), IsPreferred=1 if i < 4 else 0,
        Addr1='%d Industrial Way' % (10 + i * 11), City=city, Region=st, Postal=zp, Country='US',
        Phone='(%s) 555-%04d' % (ac, 3000 + i), Email='sales@%s.example' % n.split()[0].lower())

CATS = [('FAST', 'Fasteners', None), ('TOOL', 'Hand & power tools', None), ('PAINT', 'Paint & coatings', None),
        ('ELEC', 'Electrical', None), ('PLUMB', 'Plumbing', None), ('SAFE', 'Safety & PPE', None),
        ('GARD', 'Garden', None),
        ('FAST-SCR', 'Screws', 'FAST'), ('FAST-NB', 'Nuts & bolts', 'FAST'), ('TOOL-HND', 'Hand tools', 'TOOL'),
        ('TOOL-PWR', 'Power tools', 'TOOL'), ('ELEC-CAB', 'Cable & wire', 'ELEC')]
catid = {}
for i, (c, n, par) in enumerate(CATS):
    catid[c] = add('PRODUCT_CATEGORY', ParentId=catid.get(par), Code=c, Name=n, CatLevel=1 if par is None else 2,
                   SortOrder=i + 1)

PRODS = [  # sku, desc, cat, uom, cost, margin, supplier(1-based), weight
    ('FS-1001', 'Wood screw #8 x 1-1/2 in (box 100)', 'FAST-SCR', 'BX', 3.10, 1.65, 1, 0.9),
    ('FS-1002', 'Drywall screw #6 x 1-1/4 in (box 200)', 'FAST-SCR', 'BX', 4.25, 1.60, 1, 1.4),
    ('FS-1003', 'Deck screw #10 x 3 in (box 100)', 'FAST-SCR', 'BX', 7.80, 1.55, 1, 2.1),
    ('FS-1004', 'Machine screw M6 x 25 (pack 50)', 'FAST-SCR', 'PK', 2.60, 1.70, 1, 0.5),
    ('FS-2001', 'Hex bolt 3/8-16 x 2 in (box 50)', 'FAST-NB', 'BX', 9.40, 1.50, 1, 3.0),
    ('FS-2002', 'Hex nut 3/8-16 (box 100)', 'FAST-NB', 'BX', 4.90, 1.60, 1, 1.5),
    ('FS-2003', 'Flat washer 3/8 in (box 200)', 'FAST-NB', 'BX', 3.70, 1.65, 1, 1.2),
    ('FS-2004', 'Anchor bolt 1/2 x 6 in (box 25)', 'FAST-NB', 'BX', 14.20, 1.45, 1, 4.4),
    ('TL-1001', 'Claw hammer 16 oz', 'TOOL-HND', 'EA', 6.80, 1.70, 2, 1.6),
    ('TL-1002', 'Screwdriver set 12 piece', 'TOOL-HND', 'EA', 8.95, 1.75, 2, 1.8),
    ('TL-1003', 'Adjustable wrench 10 in', 'TOOL-HND', 'EA', 5.40, 1.80, 2, 1.2),
    ('TL-1004', 'Tape measure 25 ft', 'TOOL-HND', 'EA', 3.25, 1.85, 2, 0.7),
    ('TL-1005', 'Hacksaw with 3 blades', 'TOOL-HND', 'EA', 4.70, 1.75, 2, 1.0),
    ('TL-1006', 'Pliers combination 8 in', 'TOOL-HND', 'EA', 4.10, 1.80, 2, 0.9),
    ('TL-2001', 'Cordless drill 12V kit', 'TOOL-PWR', 'EA', 44.00, 1.45, 2, 6.0),
    ('TL-2002', 'Circular saw 7-1/4 in', 'TOOL-PWR', 'EA', 52.00, 1.40, 2, 9.5),
    ('TL-2003', 'Orbital sander 5 in', 'TOOL-PWR', 'EA', 29.50, 1.45, 6, 4.0),
    ('TL-2004', 'Jigsaw variable speed', 'TOOL-PWR', 'EA', 33.00, 1.45, 2, 5.2),
    ('PT-1001', 'Interior latex paint white 1 gal', 'PAINT', 'EA', 9.20, 1.65, 3, 11.0),
    ('PT-1002', 'Interior latex paint beige 1 gal', 'PAINT', 'EA', 9.20, 1.65, 3, 11.0),
    ('PT-1003', 'Exterior paint white 1 gal', 'PAINT', 'EA', 13.50, 1.60, 3, 11.5),
    ('PT-1004', 'Primer sealer 1 gal', 'PAINT', 'EA', 8.10, 1.65, 3, 10.5),
    ('PT-1005', 'Paint roller 9 in with tray', 'PAINT', 'EA', 2.90, 1.90, 3, 0.8),
    ('PT-1006', 'Masking tape 1.5 in (case 24)', 'PAINT', 'CS', 21.00, 1.45, 3, 6.0),
    ('EL-1001', 'Romex cable 14/2 250 ft', 'ELEC-CAB', 'EA', 38.00, 1.40, 4, 18.0),
    ('EL-1002', 'Romex cable 12/2 250 ft', 'ELEC-CAB', 'EA', 54.00, 1.40, 4, 24.0),
    ('EL-1003', 'Extension cord 25 ft 16/3', 'ELEC-CAB', 'EA', 7.30, 1.70, 4, 2.2),
    ('EL-2001', 'Duplex outlet 15A (box 10)', 'ELEC', 'BX', 6.50, 1.65, 4, 1.4),
    ('EL-2002', 'Single pole switch 15A (box 10)', 'ELEC', 'BX', 5.80, 1.65, 4, 1.2),
    ('EL-2003', 'Wire nuts assortment (jar 100)', 'ELEC', 'EA', 4.10, 1.80, 4, 0.9),
    ('PL-1001', 'Copper pipe 1/2 in x 10 ft', 'PLUMB', 'EA', 8.60, 1.55, 5, 3.0),
    ('PL-1002', 'PVC pipe 2 in x 10 ft', 'PLUMB', 'EA', 5.90, 1.60, 5, 4.5),
    ('PL-1003', 'Ball valve 1/2 in brass', 'PLUMB', 'EA', 4.40, 1.75, 5, 0.8),
    ('PL-1004', 'PTFE thread tape (case 100)', 'PLUMB', 'CS', 17.00, 1.50, 5, 3.0),
    ('PL-1005', 'Faucet kitchen single handle', 'PLUMB', 'EA', 21.00, 1.55, 5, 3.6),
    ('SF-1001', 'Safety glasses clear', 'SAFE', 'EA', 1.30, 2.10, 7, 0.2),
    ('SF-1002', 'Work gloves leather (pair)', 'SAFE', 'EA', 3.40, 1.90, 7, 0.5),
    ('SF-1003', 'Hard hat yellow', 'SAFE', 'EA', 6.10, 1.75, 7, 0.9),
    ('SF-1004', 'Dust mask N95 (box 20)', 'SAFE', 'BX', 10.80, 1.55, 7, 0.8),
    ('SF-1005', 'Ear plugs foam (box 200)', 'SAFE', 'BX', 14.50, 1.50, 7, 1.0),
    ('GD-1001', 'Garden hose 50 ft', 'GARD', 'EA', 11.00, 1.65, 8, 7.0),
    ('GD-1002', 'Potting soil 1 cu ft', 'GARD', 'EA', 3.20, 1.80, 8, 22.0),
    ('GD-1003', 'Garden spade steel', 'GARD', 'EA', 9.60, 1.65, 8, 4.4),
    ('GD-1004', 'Lawn fertilizer 20 lb', 'GARD', 'EA', 12.40, 1.60, 8, 20.0),
    ('GD-1005', 'Wheelbarrow 6 cu ft', 'GARD', 'EA', 38.00, 1.45, 8, 28.0),
    ('AB-1001', 'Sandpaper 120 grit (pack 25)', 'TOOL', 'PK', 5.10, 1.70, 6, 0.6),
    ('AB-1002', 'Sandpaper 220 grit (pack 25)', 'TOOL', 'PK', 5.10, 1.70, 6, 0.6),
    ('AB-1003', 'Cut-off wheel 4-1/2 in (box 25)', 'TOOL', 'BX', 18.00, 1.50, 6, 3.2),
    ('AB-1004', 'Grinding disc 4-1/2 in (box 10)', 'TOOL', 'BX', 13.00, 1.55, 6, 2.8),
    ('MS-1001', 'Duct tape 2 in x 60 yd', 'TOOL', 'EA', 2.80, 1.90, 3, 0.9),
    ('MS-1002', 'Utility knife with blades', 'TOOL-HND', 'EA', 2.30, 1.95, 2, 0.4),
    ('MS-1003', 'Caulk gun heavy duty', 'TOOL-HND', 'EA', 3.80, 1.85, 2, 1.1),
    ('MS-1004', 'Silicone caulk clear 10 oz', 'PLUMB', 'EA', 2.10, 1.95, 5, 0.8),
    ('MS-1005', 'Ladder aluminium 6 ft', 'TOOL', 'EA', 41.00, 1.40, 7, 14.0),
    ('MS-1006', 'LED work light 20W', 'ELEC', 'EA', 15.50, 1.60, 4, 2.4),
    ('MS-1007', 'Heavy duty trash bags (case 100)', 'GARD', 'CS', 12.60, 1.55, 8, 6.0),
    ('MS-1008', 'Zip ties 8 in (pack 100)', 'ELEC', 'PK', 1.90, 2.00, 4, 0.3),
]


def ean_check(body12):
    s = sum(int(ch) * (3 if i % 2 else 1) for i, ch in enumerate(body12))
    return str((10 - s % 10) % 10)


def money(x):
    return round(x + 1e-9, 2)


tax_id = {'STD': 1, 'RED': 2, 'EXEMPT': 3}
pcount = 0
for i, (sku, desc, cat, uom, cost, mult, sup, wt) in enumerate(PRODS):
    pcount += 1
    body = '0%011d' % (7001000 + i * 17)
    status = 'DISCONTINUED' if sku == 'GD-1004' else ('PHASE_OUT' if sku == 'AB-1004' else 'ACTIVE')
    pid = add('PRODUCT', Sku=sku, Description=desc, LongDescription=None, CategoryId=catid[cat], Status=status,
              BaseUomId=UOM[uom], Weight=wt, Dimensions=None, Barcode=body + ean_check(body), StdCost=money(cost),
              LastCost=money(cost), ListPrice=money(cost * mult), TaxCodeId=tax_id['STD'],
              ReorderPoint=20 + (i % 5) * 10, ReorderQty=100 + (i % 4) * 50, PreferredSupplierId=sup)
    add('PRODUCT_UOM', ProductId=pid, UomId=UOM[uom], ConversionFactor=1, IsSalesUom=1)
    if uom == 'EA' and i % 4 == 0:
        add('PRODUCT_UOM', ProductId=pid, UomId=UOM['CS'], ConversionFactor=12, IsSalesUom=1)
    add('SUPPLIER_PRODUCT', SupplierId=sup, ProductId=pid, SupplierSku='%s-%03d' % (SUPS[sup - 1][:3].upper(), i + 1),
        Cost=money(cost), LeadTimeDays=[5, 7, 10, 14][sup % 4], Moq=[1, 6, 12][i % 3], IsPreferred=1)
    add('PRICE_LIST_ITEM', PriceListId=1, ProductId=pid, UnitPrice=money(cost * mult))
    add('PRICE_LIST_ITEM', PriceListId=2, ProductId=pid, UnitPrice=money(cost * mult * 0.94))
    if cat in ('PAINT', 'GARD'):
        add('PRICE_LIST_ITEM', PriceListId=3, ProductId=pid, UnitPrice=money(cost * mult * 0.88))

add('DISCOUNT_RULE', Name='Fasteners 10+ boxes', RuleType='QTY_BREAK', CategoryId=catid['FAST'], GroupId=None,
    MinQty=10, DiscountPct=0.05, IsActive=1)
add('DISCOUNT_RULE', Name='Fasteners 50+ boxes', RuleType='QTY_BREAK', CategoryId=catid['FAST'], GroupId=None,
    MinQty=50, DiscountPct=0.10, IsActive=1)
add('DISCOUNT_RULE', Name='Paint 12+ gallons', RuleType='QTY_BREAK', CategoryId=catid['PAINT'], GroupId=None,
    MinQty=12, DiscountPct=0.07, IsActive=1)
add('DISCOUNT_RULE', Name='Industrial group extra', RuleType='GROUP', CategoryId=None, GroupId=3, MinQty=0,
    DiscountPct=0.02, IsActive=1)

# ---------------------------------------------------------------- stock
for pid in range(1, pcount + 1):
    for wi in range(1, 4):
        if wi == 3 and pid % 3:
            continue
        qty = rnd.randint(0, 40) * (3 if wi == 1 else 1) + (0 if pid % 11 == 0 and wi == 1 else 15)
        cost = DATA['PRODUCT'][pid - 1]['StdCost']
        add('STOCK_LEVEL', ProductId=pid, WarehouseId=wi, BinId=bins[wi][(pid * 5) % len(bins[wi])], OnHand=qty,
            Allocated=0, OnOrder=0, InTransit=0, AvgCost=cost, UpdatedAt=STAMP)
        add('STOCK_MOVEMENT', ProductId=pid, WarehouseId=wi, BinId=bins[wi][(pid * 5) % len(bins[wi])],
            MovementType='OPENING', Qty=qty, UnitCost=cost, RefType=None, RefId=None, ReasonId=None, PostedAt=STAMP,
            PostedBy='admin')

# ---------------------------------------------------------------- security
for code, desc, perms in S.ROLES:
    rid = add('APP_ROLE', RoleCode=code, Description=desc)
    for p in perms:
        add('ROLE_PERMISSION', RoleId=rid, PermissionCode=p)
ROLEID = dict((r[0], i + 1) for i, r in enumerate(S.ROLES))
USERS = [('clerk1', 'Casey Clerk', 'ORDER_CLERK', 1), ('service1', 'Sasha Service', 'CUSTOMER_SERVICE', 1),
         ('whse1', 'Wes Warehouse', 'WAREHOUSE', 1), ('purch1', 'Paula Purchasing', 'PURCHASING', 2),
         ('credit1', 'Connor Credit', 'CREDIT_CONTROL', 1), ('salesmgr1', 'Sam Manager', 'SALES_MANAGER', 1),
         ('auditor1', 'Avery Auditor', 'AUDITOR', 1), ('admin', 'System Administrator', 'SYSTEM_ADMIN', 1)]
for u, fn, role, wh in USERS:
    salt = demo_salt(u)
    uid = add('APP_USER', UserName=u, FullName=fn, Email=u + '@meridian.example', PasswordSalt=salt,
              PasswordHash=pw_hash(salt), MustChange=0, IsActive=1, IsLocked=0, FailedLogins=0, LastLogin=None,
              DefaultWarehouseId=wh)
    add('USER_ROLE', UserId=uid, RoleId=ROLEID[role])

# ---------------------------------------------------------------- jobs
JOBS = [('EDI_IMPORT', 'EDI', 5, None), ('ALLOC_RETRY', 'ALLOC', 15, None), ('REORDER_SCAN', 'REORDER', 0, '02:00'),
        ('OVERDUE_SCAN', 'CREDIT', 0, '03:00'), ('LOG_PURGE', 'MAINT', 0, '04:00'), ('ACCT_EXPORT', 'EXPORT', 0, '22:00')]
for n, t, iv, dt in JOBS:
    add('JOB_SCHEDULE', JobName=n, JobType=t, IntervalMinutes=iv, DailyTime=dt, IsEnabled=1, LastRunAt=None,
        NextRunAt=None)

# ================================================================ emit
TABLES = dict((t['name'], t) for t in S.tables())


def finalize():
    """Fill ids / audit defaults and verify keys against the schema; returns ordered list of (table, cols, rows)."""
    out = []
    for t in S.tables():
        rows = DATA.get(t['name'])
        if not rows:
            continue
        cols = [c['name'] for c in t['cols']]
        full = []
        for n, r in enumerate(rows, 1):
            r = dict(r)
            r[cols[0]] = n
            for k in r:
                if k not in cols:
                    raise SystemExit('seed: unknown column %s.%s' % (t['name'], k))
            if t['audit']:
                r.setdefault('CreatedAt', STAMP)
                r.setdefault('CreatedBy', 'seed')
                r.setdefault('UpdatedAt', STAMP)
                r.setdefault('UpdatedBy', 'seed')
            for c in t['cols']:
                if c['name'] not in r:
                    if c['null']:
                        r[c['name']] = None
                    else:
                        raise SystemExit('seed: missing NOT NULL %s.%s' % (t['name'], c['name']))
                elif r[c['name']] is None and not c['null']:
                    raise SystemExit('seed: NULL in NOT NULL %s.%s' % (t['name'], c['name']))
            full.append(r)
        out.append((t, cols, full))
    return out


def lit(c, v, prof):
    if v is None:
        return 'NULL'
    ty = c['type']
    if ty == 'bool':
        if prof == 'sqlserver':
            return '1' if v else '0'
        return 'True' if v else 'False'
    if ty in ('id', 'int'):
        return str(int(v))
    if ty in ('money', 'qty', 'rate'):
        return repr(float(v)) if not float(v).is_integer() else str(int(v))
    if ty == 'dt':
        return ("'%s'" % v) if prof == 'sqlserver' else '#%s#' % v
    return "'%s'" % str(v).replace("'", "''")


def main():
    seeddir = os.path.join(ROOT, 'database', 'seed')
    os.makedirs(seeddir, exist_ok=True)
    fin = finalize()
    total = 0
    ss = ['-- Meridian DMS demo seed (SQL Server 2000). FAKE data. Generated by tools/generate_seed.py', 'GO']
    jet = ['-- Meridian DMS demo seed (Jet 4.0). FAKE data. Generated by tools/generate_seed.py',
           '-- One INSERT per ;-terminated block.']
    for t, cols, rows in fin:
        with open(os.path.join(seeddir, t['name'].lower() + '.csv'), 'w', newline='') as f:
            wr = csv.writer(f, lineterminator='\r\n')
            wr.writerow(cols)
            for r in rows:
                wr.writerow(['' if r[c] is None else r[c] for c in cols])
        has_identity = True
        ss.append('SET IDENTITY_INSERT %s ON' % t['name'])
        ss.append('GO')
        for r in rows:
            vals_ss = ', '.join(lit(c, r[c['name']], 'sqlserver') for c in t['cols'])
            vals_jet = ', '.join(lit(c, r[c['name']], 'jet') for c in t['cols'])
            cl = ', '.join(cols)
            ss.append('INSERT INTO %s (%s) VALUES (%s)' % (t['name'], cl, vals_ss))
            jet.append('INSERT INTO %s (%s) VALUES (%s);' % (t['name'], cl, vals_jet))
            total += 1
        ss.append('GO')
        ss.append('SET IDENTITY_INSERT %s OFF' % t['name'])
        ss.append('GO')
    for path, lines in ((os.path.join(ROOT, 'database', 'sqlserver', 'seed.sql'), ss),
                        (os.path.join(ROOT, 'database', 'jet', 'seed.sql'), jet)):
        with open(path, 'w', newline='') as f:
            f.write('\r\n'.join(lines) + '\r\n')
    # config/permissions.ini (role -> permission seed)
    cfg = os.path.join(ROOT, 'config')
    os.makedirs(cfg, exist_ok=True)
    with open(os.path.join(cfg, 'permissions.ini'), 'w', newline='') as f:
        f.write('; Meridian DMS default role -> permission seed (generated by tools/generate_seed.py)\r\n')
        for code, desc, perms in S.ROLES:
            f.write('\r\n[%s]\r\nDescription=%s\r\nPermissions=%s\r\n' % (code, desc, ','.join(perms)))
    admin = [r for r in dict((t['name'], r) for t, _, r in fin)['APP_USER'] if r['UserName'] == 'admin'][0]
    print('seed tables=%d rows=%d' % (len(fin), total))
    print('admin salt=%s hash=%s' % (admin['PasswordSalt'], admin['PasswordHash']))


if __name__ == '__main__':
    main()

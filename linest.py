# from 1 to 4
# import os
# os.environ['KANDINSKY_ZOOM_RATIO'] = "3"

import numpy as np
import kandinsky
import ion
import time

height = 222
width = 321

cell_width = 120
cell_height = 20
max_cells_display = 8

white = (255, 255, 255)
dark_gray = (98, 105, 115)
light_gray = (230, 230, 238)
light_blue = (246, 250, 255)
black = (7, 7, 7)
selected_cell = (213, 214, 230)
text_grey = (164, 164, 164)
red = (255, 17, 24)
yellow = (255, 181, 49)

digit_size_px = 10

float_precision = 8

data_points = [[1.1, 11], [2.1, 12], [3.3, 13], [4.1, 14], [5.6, 15], [6.3, 16], [7.6, 17], [8.9, 18], [9.4, 19]]


class UI():

    #Shared class variables
    cursor_menu = 0
    cursor_element = 1
    cursor_pos = 1

    table_shift = 0

    data_points = data_points

    Y_intercept = True # if False then the regression will go through (0, 0)


    def __init__(self, data_points:list[list[float]]):
        self.upper_menu()
    
    def upper_menu(self):
        # Color indices: 0-> dark_gray (menu not open), 1-> white (menu open), 2-> selected_cell (if selected)
        color_index_DATA = 2 if (self.cursor_element == 0 and self.cursor_pos == 0 and self.cursor_menu == 0) else (1 if self.cursor_menu == 0 else 0)
        color_index_GRAPH = 2 if (self.cursor_element == 0 and self.cursor_pos == 0 and self.cursor_menu == 1) else (1 if self.cursor_menu == 1 else 0)
        color_index_LINEST = 2 if (self.cursor_element == 0 and self.cursor_pos == 0 and self.cursor_menu == 2) else (1 if self.cursor_menu == 2 else 0)

        kandinsky.fill_rect(0, 0, int(width/3), 23, [dark_gray, white, selected_cell][color_index_DATA]) #00
        kandinsky.draw_string("Data", int(width/6-20), 3, [white, dark_gray, dark_gray][color_index_DATA], [dark_gray, white, selected_cell][color_index_DATA]) #00
        
        kandinsky.fill_rect(int(width/3), 0, int(width/3), 23, [dark_gray, white, selected_cell][color_index_GRAPH])
        kandinsky.draw_string("Graph", int(width/2-25), 3, [white, dark_gray, dark_gray][color_index_GRAPH], [dark_gray, white, selected_cell][color_index_GRAPH])
        
        kandinsky.fill_rect(int(2*width/3), 0, int(width/3), 23, [dark_gray, white, selected_cell][color_index_LINEST])
        kandinsky.draw_string("Linest", int(5*width/6-30), 3, [white, dark_gray, dark_gray][color_index_LINEST], [dark_gray, white, selected_cell][color_index_LINEST])

    def menu_keys(self) -> bool:
        news = False

        if ion.keydown(ion.KEY_LEFT):
            if self.cursor_element == 0 and self.cursor_pos == 0 and self.cursor_menu > 0:
                self.cursor_menu -= 1
                news = True
                
        elif ion.keydown(ion.KEY_RIGHT):
            if self.cursor_element == 0 and self.cursor_pos == 0 and self.cursor_menu < 2:
                self.cursor_menu += 1
                news = True
        
        elif ion.keydown(ion.KEY_DOWN):
            if self.cursor_element == 0:
                self.cursor_element = 1
                self.cursor_pos = 0
                news = True

        return news



class editor(UI):
    def __init__(self, data_points:list[list[float]]):
        super().__init__(data_points)

        self.field_keys = {
            '1': ion.KEY_ONE,
            '2': ion.KEY_TWO,
            '3': ion.KEY_THREE,
            '4': ion.KEY_FOUR,
            '5': ion.KEY_FIVE,
            '6': ion.KEY_SIX,
            '7': ion.KEY_SEVEN,
            '8': ion.KEY_EIGHT,
            '9': ion.KEY_NINE,
            '0': ion.KEY_ZERO,
            '.': ion.KEY_DOT,

            'ln': ion.KEY_LN,
            'log': ion.KEY_LOG,
            'exp': ion.KEY_EXP,
            '^': ion.KEY_POWER,
            'sin': ion.KEY_SINE,
            'cos': ion.KEY_COSINE,
            'tan': ion.KEY_TANGENT,
            'pi': ion.KEY_PI,
            'sqrt': ion.KEY_SQRT,
            '^2': ion.KEY_SQUARE,

            '(': ion.KEY_LEFTPARENTHESIS,
            ')': ion.KEY_RIGHTPARENTHESIS,
            '*': ion.KEY_MULTIPLICATION,
            '/': ion.KEY_DIVISION,
            '+': ion.KEY_PLUS,
            '-': ion.KEY_MINUS,
        }

        kandinsky.fill_rect(0, 23, width, 199, light_gray)
    
    def update_vars(self):
        self.data_points = UI.data_points
        self.cursor_element = UI.cursor_element
        self.cursor_pos = UI.cursor_pos
        self.table_shift = UI.table_shift

    def warning(self, message_l1:str, message_l2:str, cancel_confirm:bool) -> bool:
        confirm = False # For cursor on ui

        #box
        kandinsky.fill_rect(20, 25, width-20*2, 145, black)

        #text
        kandinsky.draw_string("Warning", int(width/2-3.5*digit_size_px), 28, white, black)
        kandinsky.draw_string(message_l1, int(width/2-len(message_l1)/2*digit_size_px), 75, white, black)
        kandinsky.draw_string(message_l2, int(width/2-len(message_l2)/2*digit_size_px), 95, white, black)

        news = True
        while True:
            if ion.keydown(ion.KEY_OK) or ion.keydown(ion.KEY_EXE):
                kandinsky.fill_rect(0, 23, width, 199, light_gray)
                return confirm if cancel_confirm else None

            elif ion.keydown(ion.KEY_LEFT) and confirm == True:
                confirm = False
                news = True
            elif ion.keydown(ion.KEY_RIGHT) and confirm == False:
                confirm = True
                news = True

            if cancel_confirm and news:
                #buttons
                kandinsky.fill_rect(20+5, 145, int(280/2-7.5), 20, [yellow, white][int(confirm)])
                kandinsky.draw_string("Cancel", int(320/2 - 130/2 - 3*digit_size_px), 147, black, [yellow, white][int(confirm)])

                kandinsky.fill_rect(int(width/2+2.5), 145, int(280/2-7.5), 20, [white, yellow][int(confirm)])
                kandinsky.draw_string("Confirm", int(320/2 + 130/2 - 3.5*digit_size_px), 147, black, [white, yellow][int(confirm)])

                news = False

            time.sleep(0.1)

    def draw_editor(self):

        self.update_vars()

        if self.table_shift > 0:
            kandinsky.fill_rect(0, 23, width, 199, light_gray)

        # Cells
        #   Header
        kandinsky.fill_rect(int(width/2 - cell_width), 33, cell_width*2, 2, red)
        kandinsky.fill_rect(int(width/2 - cell_width), 35, cell_width, cell_height, [white, selected_cell][self.cursor_element == 1 and self.cursor_pos == 0]) #10
        kandinsky.fill_rect(int(width/2), 35, cell_width, cell_height, [white, selected_cell][self.cursor_element == 2 and self.cursor_pos == 0]) #20
        kandinsky.draw_string("X", int(width/2 - cell_width/2 - 4), 37, red, [white, selected_cell][self.cursor_element == 1 and self.cursor_pos == 0]) #10
        kandinsky.draw_string("Y", int(width/2 + cell_width/2 - 4), 37, red, [white, selected_cell][self.cursor_element == 2 and self.cursor_pos == 0]) #20

        minimum_bound = self.table_shift
        maximum_bound = len(self.data_points) - minimum_bound

        #   Data
        for index, data_point in enumerate(self.data_points[minimum_bound :]):
            if self.cursor_element == 1 and self.cursor_pos == index + minimum_bound + 1:
                kandinsky.fill_rect(int(width/2 - cell_width), 55+cell_height*index, cell_width, cell_height, selected_cell)
                kandinsky.draw_string(str(data_point[0]), int(width/2 - cell_width +2), 57+cell_height*index, black, selected_cell)
            else:
                kandinsky.fill_rect(int(width/2 - cell_width), 55+cell_height*index, cell_width, cell_height, [light_blue, white][(index +minimum_bound) % 2])
                kandinsky.draw_string(str(data_point[0]), int(width/2 - cell_width +2), 57+cell_height*index, black, [light_blue, white][(index + minimum_bound) % 2])
            
            if self.cursor_element == 2 and self.cursor_pos == index + minimum_bound + 1:
                kandinsky.fill_rect(int(width/2), 55+cell_height*index, cell_width, cell_height, selected_cell)
                kandinsky.draw_string(str(data_point[1]), int(width/2 +2), 57+cell_height*index, black, selected_cell)
            else:
                kandinsky.fill_rect(int(width/2), 55+cell_height*index, cell_width, cell_height, [light_blue, white][(index +minimum_bound) % 2])
                kandinsky.draw_string(str(data_point[1]), int(width/2 +2), 57+cell_height*index, black, [light_blue, white][(index +minimum_bound) % 2])
            
        #New entry field
        if self.cursor_element == 1 and self.cursor_pos == len(self.data_points) + 1:
            kandinsky.fill_rect(int(width/2 - cell_width), 55+cell_height*(maximum_bound), cell_width, cell_height, selected_cell)
        else:
            kandinsky.fill_rect(int(width/2 - cell_width), 55+cell_height*(maximum_bound), cell_width, cell_height, [light_blue, white][(len(self.data_points) +minimum_bound) % 2])

        if self.cursor_element == 2 and self.cursor_pos == len(self.data_points) + 1:
            kandinsky.fill_rect(int(width/2), 55+cell_height*(maximum_bound), cell_width, cell_height, selected_cell)
        else:
            kandinsky.fill_rect(int(width/2), 55+cell_height*(maximum_bound), cell_width, cell_height, [light_blue, white][(len(self.data_points) +minimum_bound) % 2])

    def draw_field_editor(self, value:str, x_field_pos:int, digit_cursor:int, cursor=True):
        self.update_vars()
        #white field
        kandinsky.fill_rect(x_field_pos, 55+cell_height*(self.cursor_pos-1 - self.table_shift), cell_width, cell_height, white)
        #value
        kandinsky.draw_string(str(value), x_field_pos + 2, 57+cell_height*(self.cursor_pos-1 - self.table_shift), black, white)
        #cursor
        kandinsky.fill_rect(x_field_pos + digit_size_px*digit_cursor +2, 57 + cell_height*(self.cursor_pos-1 - self.table_shift), 1, 16, black)
    
    def field_editor(self):
        self.update_vars()
        try:
            value = round(self.data_points[self.cursor_pos -1][self.cursor_element-1], 10) # Round To avoid floating point artefacts
            str_value = str(value)

        except: # If the user selects the "new cell" one, it will go beyond the data points list
            self.data_points.append([0, 0])
            self.draw_editor()
            value = 0
            str_value = ""
            
        x_field_pos = int(width/2 - cell_width) if (self.cursor_element == 1) else int(width/2)

        digit_cursor = len(str_value)
        
        news = True # False if nothing has changed within a loop
        time.sleep(0.2) # Not to break because of the OK to launch this menu
        while True:
            
            if ion.keydown(ion.KEY_LEFT) and digit_cursor > 0:
                digit_cursor -= 1
                news = True
            elif ion.keydown(ion.KEY_RIGHT) and digit_cursor < len(str(value)):
                digit_cursor += 1
                news = True
            
            elif ion.keydown(ion.KEY_BACKSPACE) and digit_cursor > 0:
                str_value = str_value[:digit_cursor-1] + str_value[digit_cursor:]
                digit_cursor -=1
                news = True
            
            elif ion.keydown(ion.KEY_OK) or ion.keydown(ion.KEY_EXE) or ion.keydown(ion.KEY_UP) or ion.keydown(ion.KEY_DOWN):
                break

            for key in self.field_keys.keys():
                if ion.keydown(self.field_keys.get(key)):
                    str_value = str_value[:digit_cursor] + key + str_value[digit_cursor:]
                    digit_cursor += len(key)
                    news = True
            
            if news:
                self.draw_field_editor(str_value, x_field_pos, digit_cursor, self.cursor_pos)
                news = False

            time.sleep(0.1)
        
        try:
            value = 0 if str_value == "" else round(float(str_value), float_precision) # For now
        except:
            raise ValueError("Undefined value")

        if (value % 1 == 0): # The values are floats except if they are integers (so that it shows 12 instead of 12.0)
            value = int(value)

        try:
            self.data_points[self.cursor_pos -1][self.cursor_element -1] = value
        except: # New cell
            self.data_points[-1][self.cursor_element -1] = value

        UI.data_points = self.data_points

        return self.data_points

    def options(self):
        self.update_vars()
        
        kandinsky.fill_rect(0, 23, width, 199, light_gray)

        kandinsky.fill_rect(0, 23, width, 1, selected_cell)
        kandinsky.fill_rect(0, 24, width, 19, white)
        kandinsky.draw_string("%s column options" % ('X' if self.cursor_element == 1 else 'Y'), int(width/2-8.5*digit_size_px), 24, text_grey, white)
        kandinsky.fill_rect(0, 43, width, 1, selected_cell)

        options_ = {"Sort": 'By increasing values',
                    "Fill with a formula": '',
                    "Model": 'Linear' if self.Y_intercept else 'Proportional',
                    "Clear column": ''}

        def draw_cells(self, options_:dict):

            for index, key in enumerate(options_.keys()):
                #Cell
                kandinsky.fill_rect(20, 60+index*(cell_height + 5), 280, (cell_height + 5), [white, selected_cell][index == self.cursor_pos])
                #Text
                kandinsky.draw_string(key, 28, 64+index*(cell_height + 5), black, [white, selected_cell][index == self.cursor_pos])
                kandinsky.draw_string(options_.get(key), 292 - len(options_.get(key))*digit_size_px, 64+index*(cell_height + 5), text_grey, [white, selected_cell][index == self.cursor_pos])
                #Border
                kandinsky.fill_rect(20, 60+index*(cell_height + 5), 280, 1, selected_cell)
                kandinsky.fill_rect(20, (60 + cell_height + 5)+index*(cell_height + 5), 280, 1, selected_cell)
                kandinsky.fill_rect(20, 60+index*(cell_height + 5), 1, (cell_height + 5)+1, selected_cell)
                kandinsky.fill_rect(300, 60+index*(cell_height + 5), 1, (cell_height + 5)+1, selected_cell)
        
        time.sleep(0.2)
        news = True
        while True:
            if ion.keydown(ion.KEY_UP):
                if self.cursor_pos > 0:
                    self.cursor_pos -=1
                    news = True
            elif ion.keydown(ion.KEY_DOWN):
                if self.cursor_pos < len(options_) -1:
                    self.cursor_pos += 1
                    news = True
            elif ion.keydown(ion.KEY_OK) or ion.keydown(ion.KEY_EXE):
                if self.cursor_pos == 0:
                    self.data_points.sort()
                elif self.cursor_pos == 1:
                    pass
                elif self.cursor_pos == 2:
                    self.Y_intercept = not self.Y_intercept
                else: # Clear data
                    for data_point in self.data_points: # replace column with zeros
                        data_point[self.cursor_element -1] = 0
                    if self.data_points.count([0, 0]) == len(self.data_points): # If both columns are only filled with zeros, it will delete the table
                        self.data_points = []
                        
                self.cursor_pos = 0
                break
            elif ion.keydown(ion.KEY_BACKSPACE): # Instead of back
                break
            
            if news:
                draw_cells(self, options_)
                time.sleep(0.1)
                news = False

    def key_strokes(self) -> bool:
        self.update_vars()
        
        news = False

        if ion.keydown(ion.KEY_LEFT):
            if self.cursor_element == 2:
                self.cursor_element -= 1
                news = True

        elif ion.keydown(ion.KEY_RIGHT):
            if self.cursor_element == 1:
                self.cursor_element += 1
                news = True

        elif ion.keydown(ion.KEY_UP):
            if (self.cursor_element == 1 or self.cursor_element == 2) and self.cursor_pos == 0:
                self.cursor_element = 0
                news = True
            elif self.cursor_element != 0:
                self.cursor_pos -= 1
                news = True
            
            if self.cursor_pos == self.table_shift and self.cursor_pos != 0:
                self.table_shift -=1
                news = True

        elif ion.keydown(ion.KEY_DOWN):
            if self.cursor_element != 0 and self.cursor_pos < len(self.data_points) +1:
                self.cursor_pos += 1
                news = True

            if self.cursor_pos > max_cells_display and self.table_shift != self.cursor_pos - max_cells_display: # second condition to avoid new refresh
                self.table_shift = self.cursor_pos - max_cells_display
                news = True
        
        elif ion.keydown(ion.KEY_OK):
            if self.cursor_element != 0 and self.cursor_pos != 0:
                self.field_editor()
                time.sleep(0.1) # not to record again the OK stroke
                self.draw_editor()
                news = True
            else:
                self.options()
                kandinsky.fill_rect(0, 23, width, 199, light_gray)
                news = True
        
        elif ion.keydown(ion.KEY_BACKSPACE):
            if self.cursor_element != 0 and self.cursor_pos == 0: #header
                if self.warning("All data in column %s" % ('X' if self.cursor_element == 1 else 'Y'), "will be deleted", True):
                    for data_point in self.data_points: # replace column with zeros
                        data_point[self.cursor_element -1] = 0
                    if self.data_points.count([0, 0]) == len(self.data_points): # If both columns are only filled with zeros, it will delete the table
                        self.data_points = []
                    news = True
            elif self.cursor_pos -1 < len(self.data_points): # Delete data point
                del self.data_points[self.cursor_pos -1]

                kandinsky.fill_rect(0, 23, width, 199, light_gray)                
                news = True

        UI.cursor_element = self.cursor_element
        UI.cursor_pos = self.cursor_pos
        UI.table_shift = self.table_shift
        UI.data_points = self.data_points
        UI.Y_intercept = self.Y_intercept

        if self.cursor_element == 0: # So that the upper menu is updated, since it usually only get updated when a key is pressed
            UI.upper_menu(UI)
        
        return news


class grapher(UI):
    def __init__(self, data_points:list[list[float]]):
        super().__init__(data_points)

        kandinsky.fill_rect(0, 0, width, height, white)

        kandinsky.fill_rect(0, 23, width, 199, light_gray)

        kandinsky.draw_string("Working on it!", 100, 40, black, light_gray)

class linest(UI):
    def __init__(self, data_points:list[list[float]]):
        super().__init__(data_points)
        self.update_vars()

        kandinsky.fill_rect(0, 23, width, 199, light_gray)
        
        if not self.suitable_data():

            kandinsky.draw_string("Data not suitable", int(width/2 - 17/2 * digit_size_px), 40, black, light_gray)
        else:
            self.calc()
            self.draw_linest()
    
    def suitable_data(self) -> bool:
        self.update_vars()

        return (len(self.data_points) > 0 and not self.Y_intercept) or (len(self.data_points) > 1 and self.Y_intercept)

    def update_vars(self):
        self.Y_intercept = UI.Y_intercept
        self.cursor_element = UI.cursor_element
        self.cursor_pos = UI.cursor_pos
        self.table_shift = UI.table_shift
        self.data_points = UI.data_points

    def residue(self, index:int, a_min:float, b_min:float, x:list[float], y:list[float]):
        return y[index] - (a_min * x[index] + b_min)

    def calc(self, log=False):
        self.update_vars()

        if not self.suitable_data():
            return None

        self.x = [i[0] for i in self.data_points]
        self.y = [i[1] for i in self.data_points]

        self.n = len(data_points)

        self.x_mean = np.mean(self.x)
        self.y_mean = np.mean(self.y)
        self.xy_mean = np.mean([self.x[i] * self.y[i] for i in range(self.n)])
        self.x2_mean = np.mean([self.x[i]**2 for i in range(self.n)]) #x squared mean
        self.y2_mean = np.mean([self.y[i]**2 for i in range(self.n)])

        self.Sxx = np.sum([(self.x[i] - self.x_mean)**2 for i in range(self.n)])
        self.Sxy = np.sum([(self.x[i] - self.x_mean)*(self.y[i] - self.y_mean) for i in range(self.n)])

        self.Sum_x_sq = sum([self.x[i]**2 for i in range(self.n)])

        if self.Y_intercept:
            self.a_min = self.Sxy/self.Sxx
            self.b_min = self.y_mean - self.a_min * self.x_mean

            self.E = sum([self.residue(i, self.a_min, self.b_min, self.x, self.y)**2 for i in range(self.n)])

            self.variance_a = (1/(self.n-2) * self.E) / self.Sxx
            self.variance_b = self.variance_a * (1/self.n) * self.Sum_x_sq
            
            self.R2 = (self.xy_mean - self.x_mean * self.y_mean)**2 / abs((self.x2_mean - self.x_mean **2) * (self.y2_mean - self.y_mean**2))

            if log:
                print("Linear regression with least squared method:")
                print("y = (%s ± %s)x + (%s ± %s)" % (round(self.a_min, float_precision), round(self.variance_a**0.5, float_precision),round(self.b_min, float_precision), round(self.variance_b**0.5, float_precision)))
                print("with a minimized error of %s (sum of squared residues)," % (round(self.E, float_precision)))
                print("and an R² of %s." % (round(self.R2, 10)))

    def draw_linest(self):
        self.update_vars()

        table = {'Number of points': self.n,
                'x mean': round(self.x_mean, float_precision),
                'y mean': round(self.y_mean, float_precision),
                'Regression': 'y=a·x+b' if self.Y_intercept else 'y=a·x',
                'Coefficient a': round(self.a_min, float_precision),
                'Coefficient b': round(self.b_min, float_precision),
                'Variance of a': round(self.variance_a, float_precision),
                'Variance of b': round(self.variance_b, float_precision) if self.Y_intercept else 'undef',
                'Σ squared residues': round(self.E, float_precision),
                'R2': round(self.R2, float_precision)}
        
        minimum_bound = self.table_shift

        kandinsky.fill_rect(int(6*width/10 +5), 33, int(4*width/10 -10), 2, red)
        
        for index, key in enumerate(list(table.keys())[minimum_bound :]):
            
            if self.cursor_element == 1 and self.cursor_pos == index + minimum_bound:
                kandinsky.fill_rect(5, 35+cell_height*index, int(6*width/10 -5), cell_height, selected_cell)
                kandinsky.draw_string(str(key), int(6*width/10 - (len(key) +0.6)*digit_size_px), 37+cell_height*index, black, selected_cell)
            else:
                kandinsky.fill_rect(5, 35+cell_height*index, int(6*width/10 -5), cell_height, [light_blue, white][(index +minimum_bound) % 2])
                kandinsky.draw_string(str(key), int(6*width/10 - (len(key)+0.6)*digit_size_px), 37+cell_height*index, black, [light_blue, white][(index + minimum_bound) % 2])
            
            if self.cursor_element == 2 and self.cursor_pos == index + minimum_bound:
                kandinsky.fill_rect(int(6*width/10 +5), 35+cell_height*index, int(4*width/10 -10), cell_height, selected_cell)
                kandinsky.draw_string(str(table.get(key)), int(6*width/10 +7), 37+cell_height*index, black, selected_cell)
            else:
                kandinsky.fill_rect(int(6*width/10 +5), 35+cell_height*index, int(4*width/10 -10), cell_height, [light_blue, white][(index +minimum_bound) % 2])
                kandinsky.draw_string(str(table.get(key)), int(6*width/10 +7), 37+cell_height*index, black, [light_blue, white][(index +minimum_bound) % 2])

    def key_strokes(self) -> bool:
        self.update_vars()
        
        news = False

        if ion.keydown(ion.KEY_LEFT):
            if self.cursor_element == 2:
                self.cursor_element -= 1
                news = True

        elif ion.keydown(ion.KEY_RIGHT):
            if self.cursor_element == 1:
                self.cursor_element += 1
                news = True

        elif ion.keydown(ion.KEY_UP):
            if (self.cursor_element == 1 or self.cursor_element == 2) and self.cursor_pos == 0:
                self.cursor_element = 0
                news = True
            elif self.cursor_element != 0:
                self.cursor_pos -= 1
                news = True
            
            if self.cursor_pos == self.table_shift -1:# and self.cursor_pos != 0:
                self.table_shift -=1
                kandinsky.fill_rect(0, 23, width, 199, light_gray)
                news = True

        elif ion.keydown(ion.KEY_DOWN):
            if self.cursor_element != 0 and self.cursor_pos < 9:
                self.cursor_pos += 1
                news = True

            if self.cursor_pos > max_cells_display and self.table_shift != self.cursor_pos - max_cells_display: # second condition to avoid new refresh
                self.table_shift = self.cursor_pos - max_cells_display
                kandinsky.fill_rect(0, 23, width, 199, light_gray)
                news = True

        UI.cursor_element = self.cursor_element
        UI.cursor_pos = self.cursor_pos
        UI.table_shift = self.table_shift

        if self.cursor_element == 0: # So that the upper menu is updated, since it usually only get updated when a key is pressed
            UI.upper_menu(UI)
        
        return news

def main():
    try:
        GRAPHER_OBJECT = grapher(data_points)
        LINEST_OBJECT = linest(data_points)
        EDITOR_OBJECT = editor(data_points)
        EDITOR_OBJECT.draw_editor()

        UI.upper_menu(UI)

        while True:
            
            if UI.cursor_element == 0: #Is it on the menu
                
                if UI.menu_keys(UI):
                    if (UI.cursor_menu == 0):
                        EDITOR_OBJECT.draw_editor()
                    elif (UI.cursor_menu == 1):
                        GRAPHER_OBJECT.__init__(UI.data_points)
                    elif (UI.cursor_menu == 2):
                        LINEST_OBJECT.__init__(UI.data_points)
                    
                    UI.upper_menu(UI)
                    time.sleep(0.1)

            
            elif UI.cursor_menu == 0:
                if EDITOR_OBJECT.key_strokes():
                    EDITOR_OBJECT.draw_editor()
                    time.sleep(0.1)
            elif UI.cursor_menu == 1:
                GRAPHER_OBJECT.key_strokes()
                time.sleep(0.1)
            elif UI.cursor_menu == 2:
                if LINEST_OBJECT.key_strokes():
                    if LINEST_OBJECT.suitable_data():
                        LINEST_OBJECT.draw_linest()
                    else:
                        LINEST_OBJECT.__init__(UI.data_points)
                    time.sleep(0.1)

            # time.sleep(.1)
    except KeyboardInterrupt:
        LINEST_OBJECT.calc(True)
        print(UI.data_points)
        pass
    except Exception as e:
        raise e


if __name__ == "__main__":
    main()